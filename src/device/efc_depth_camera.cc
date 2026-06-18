#include "bitbot_efc/device/efc_depth_camera.hpp"

namespace bitbot {

EfcDepthCamera::EfcDepthCamera(const pugi::xml_node& device_node)
    : EfcDevice(device_node) {
  basic_type_ = (uint32_t)BasicDeviceType::USER_DEFINE;
  type_ = (uint32_t)EfcDeviceType::EFC_DEPTH_CAMERA;
  monitor_header_.headers = {"width", "height","delay", "frequency"};
  monitor_data_.resize(monitor_header_.headers.size());

  width_ = device_node.attribute("width").as_uint();
  height_ = device_node.attribute("height").as_uint();
  depth_obs_.resize(width_ * height_);
  depth_obs_.setConstant(0.5);

  debug_vis_ = device_node.attribute("debug_vis").as_bool(false);
  last_update_time_ = std::chrono::steady_clock::now();

  depth_subscriber_ = std::make_shared<DepthSubType>(
      device_node.attribute("domain_id").as_int(),
      device_node.attribute("participant_name").as_string(),
      device_node.attribute("topic_name").as_string());
}

EfcDepthCamera::~EfcDepthCamera() {}

void EfcDepthCamera::Input(const DdsInterface::Ptr dds_interface) {
  if (!depth_subscriber_->MessageAvailable()) {
  } else {
    // std::cout << "[EfcDepthCamera] Received new depth image. Processing..."
    //           << std::endl;
    auto this_time = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                       this_time - last_update_time_)
                       .count() /
                   1000.0;
    last_update_time_ = this_time;
    counter_++;
    // frequency_ =
    //     frequency_ * (counter_ - 1) / counter_ + (1.0 / elapsed) / counter_;
    frequency_ = 1.0 / elapsed;

    auto image_msg = depth_subscriber_->GetMessage();

    auto msg_time = std::chrono::system_clock::time_point(
        std::chrono::nanoseconds(
            static_cast<int64_t>(image_msg->header().stamp().sec()) * 1000000000LL +
            static_cast<int64_t>(image_msg->header().stamp().nanosec())));
    delay_ = std::chrono::duration_cast<std::chrono::microseconds>(
                 std::chrono::system_clock::now() - msg_time)
                 .count() /
             1e3;
    cv::Mat depth_image(static_cast<int>(image_msg->height()),
                        static_cast<int>(image_msg->width()), CV_16UC1,
                        const_cast<uint8_t*>(image_msg->data().data()));

    // Resize image
    cv::Mat resized;
    cv::resize(depth_image, resized, cv::Size(64, 36), 0, 0, cv::INTER_NEAREST);

    // Convert to meters
    cv::Mat depth_in_meters;
    resized.convertTo(depth_in_meters, CV_32F, 1.0 / 1000.0);

    // Crop image
    int crop_top = 18, crop_bottom = 0, crop_left = 16, crop_right = 16;
    cv::Rect roi(crop_left, crop_top,
                 depth_in_meters.cols - crop_left - crop_right,
                 depth_in_meters.rows - crop_top - crop_bottom);
    cv::Mat cropped = depth_in_meters(roi);

    // Inpaint missing values (below threshold)
    // cv::Mat mask = (cropped < 0.2);
    // cv::Mat inpainted;
    // cv::inpaint(cropped, mask, inpainted, 3, cv::INPAINT_NS);

    cv::Mat mask_too_far = (cropped > 4.0);
    cropped.setTo(0.0, mask_too_far);

    cv::Mat mask = (cropped < 0.2);
    cv::Mat inpainted;
    cv::inpaint(cropped, mask, inpainted, 3, cv::INPAINT_NS);

    // Gaussian blur (kernel=3, sigma=1, same as training config)
    cv::Mat blurred;
    cv::GaussianBlur(inpainted, blurred, cv::Size(3, 3), 1.0, 1.0,
                     cv::BORDER_REFLECT);

    // Normalize blurred depth to [0, 1]
    float min_depth = 0.0f;
    float max_depth = 2.5f;
    cv::Mat normalized;
    cv::Mat clipped;
    cv::min(blurred, max_depth, clipped);
    cv::max(clipped, min_depth, clipped);
    normalized = (clipped - min_depth) / (max_depth - min_depth);

    std::memcpy(depth_obs_.data(), normalized.data,
                depth_obs_.size() * sizeof(float));

    // auto image_msg = depth_subscriber_->GetMessage();
    //
    // auto msg_time = std::chrono::system_clock::time_point(
    //     std::chrono::nanoseconds(
    //         static_cast<int64_t>(image_msg->header().stamp().sec()) * 1000000000LL +
    //         static_cast<int64_t>(image_msg->header().stamp().nanosec())));
    // delay_ = std::chrono::duration_cast<std::chrono::microseconds>(
    //              std::chrono::system_clock::now() - msg_time)
    //              .count() /
    //          1e3;
    // cv::Mat depth_image(static_cast<int>(image_msg->height()),
    //                     static_cast<int>(image_msg->width()), CV_16UC1,
    //                     const_cast<uint8_t*>(image_msg->data().data()));
    //
    // // Resize image
    // cv::Mat resized;
    // cv::resize(depth_image, resized, cv::Size(64, 36), 0, 0, cv::INTER_NEAREST);
    //
    // // Convert to meters
    // cv::Mat depth_in_meters;
    // resized.convertTo(depth_in_meters, CV_32F, 1.0 / 1000.0);
    //
    // // Inpaint missing values (below threshold)
    // cv::Mat mask = (depth_in_meters< 0.2);
    // cv::Mat inpainted;
    // cv::inpaint(depth_in_meters , mask, inpainted, 3, cv::INPAINT_NS);
    //
    // // Gaussian blur (kernel=3, sigma=1, same as training config)
    // cv::Mat blurred;
    // cv::GaussianBlur(inpainted, blurred, cv::Size(3, 3), 1.0, 1.0,
    //                  cv::BORDER_REFLECT);
    //
    // // Crop image
    // int crop_top = 18, crop_bottom = 0, crop_left = 16, crop_right = 16;
    // cv::Rect roi(crop_left, crop_top,
    //              blurred.cols - crop_left - crop_right,
    //              blurred.rows - crop_top - crop_bottom);
    // cv::Mat cropped = blurred(roi);
    //
    //
    // // Normalize blurred depth to [0, 1]
    // float min_depth = 0.0f;
    // float max_depth = 2.5f;
    // cv::Mat normalized;
    // cv::Mat clipped;
    // cv::min(cropped, max_depth, clipped);
    // cv::max(clipped, min_depth, clipped);
    // normalized = (clipped - min_depth) / (max_depth - min_depth);
    //
    // std::memcpy(depth_obs_.data(), normalized.data,
    //             depth_obs_.size() * sizeof(float));
  }

  if (debug_vis_) {
    // Visualization for arbitrary image size, scale by max (Python style)
    cv::Mat vis_image(18, 32, CV_32F, depth_obs_.data());

    double minVal = 0.0, maxVal = 1.0;
    cv::Mat img8u;
    if (maxVal < 1e-6) {
      // Avoid divide by zero if all zero
      img8u = cv::Mat::zeros(vis_image.size(), CV_8U);
    } else {
      vis_image.convertTo(
          img8u, CV_8U,
          255.0 / maxVal);  // Only scale by max, do not subtract min
    }
    cv::Mat img_big;
    int scale = 5;
    cv::resize(img8u, img_big, cv::Size(img8u.cols * scale, img8u.rows * scale),
               0, 0, cv::INTER_AREA);
    cv::namedWindow("depth_obs", cv::WINDOW_GUI_NORMAL);
    cv::imshow("depth_obs", img_big);
    cv::waitKey(1);
  }
}

void EfcDepthCamera::Output(const DdsInterface::Ptr dds_interface) {}

void EfcDepthCamera::UpdateModel(const DdsInterface::Ptr dds_interface) {}

void EfcDepthCamera::UpdateRuntimeData() {
  monitor_data_[0] = width_;
  monitor_data_[1] = height_;
  monitor_data_[2] = delay_;
  monitor_data_[3] = frequency_;
}

}  // namespace bitbot
