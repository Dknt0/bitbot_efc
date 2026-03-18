#include <chrono>
#include <thread>

#include <opencv2/opencv.hpp>

#include "Image/ImagePubSubTypes.h"
#include "bitbot_efc/dds/dds_pubsub.hpp"

constexpr int kDomainId{0};
constexpr std::string_view kParticipantName{"TestDepthImageSubscriber"};
constexpr std::string_view kTopicName{"rt/camera/depth/image_raw"};

int main() {
  // Create DDS subscriber for Image type on domain 0
  auto subscriber =
      std::make_shared<bitbot::ImageSubscriber<sensor_msgs::msg::ImagePubSubType>>(
          kDomainId, kParticipantName.data(), kTopicName.data());

  std::cout << "Created Image subscriber on domain " << kDomainId
            << " with topic: " << kTopicName << std::endl;
  std::cout << "Waiting for depth image messages..." << std::endl;

  uint32_t frame_count = 0;

  while (true) {
    if (subscriber->MessageAvailable()) {
      auto image_msg = subscriber->GetMessage();

      frame_count++;

      // Convert DDS Image to cv::Mat
      cv::Mat depth_image(
          static_cast<int>(image_msg->height()),
          static_cast<int>(image_msg->width()),
          CV_16UC1,
          const_cast<uint8_t*>(image_msg->data().data()));

      // Normalize to 8-bit for display (0-65535 -> 0-255)
      cv::Mat display_image;
      cv::normalize(depth_image, display_image, 0, 255, cv::NORM_MINMAX, CV_8U);

      // Apply colormap for better visualization
      cv::Mat color_image;
      cv::applyColorMap(display_image, color_image, cv::COLORMAP_JET);

      // Display the image
      cv::imshow("Depth Image", color_image);
      cv::waitKey(1);

      // Print message details
      std::cout << "=== Frame " << frame_count << " ===" << std::endl;
      std::cout << "Resolution: " << image_msg->width() << "x"
                << image_msg->height() << std::endl;
      std::cout << "Encoding: " << image_msg->encoding() << std::endl;
      std::cout << "Is Big Endian: " << static_cast<int>(image_msg->is_bigendian())
                << std::endl;
      std::cout << "Data size: " << image_msg->data().size() << " bytes"
                << std::endl;

      // Print header info
      std::cout << "Frame ID: " << image_msg->header().frame_id() << std::endl;
      std::cout << "Timestamp: " << image_msg->header().stamp().sec() << " s, "
                << image_msg->header().stamp().nanosec() << " ns" << std::endl;
      std::cout << std::endl;
    } else {
      // Sleep briefly when no message is available
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
  }

  cv::destroyAllWindows();
  return 0;
}
