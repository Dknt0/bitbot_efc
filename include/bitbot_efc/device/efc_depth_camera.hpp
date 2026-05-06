#ifndef EFC_DEPTH_CAMERA_HPP
#define EFC_DEPTH_CAMERA_HPP

#include <Eigen/Core>
#include <chrono>
#include <opencv2/opencv.hpp>

#include "Image/ImagePubSubTypes.h"
#include "bitbot_efc/device/efc_device.hpp"

namespace bitbot {

class EfcDepthCamera final : public EfcDevice {
  using DepthSubType = ImageSubscriber<sensor_msgs::msg::ImagePubSubType>;

 public:
  EfcDepthCamera(const pugi::xml_node& device_node);
  ~EfcDepthCamera();

  Eigen::Vector<float, Eigen::Dynamic> const& GetDepthObs() const {
    return depth_obs_;
  }

 private:
  virtual void Input(const DdsInterface::Ptr dds_interface) final;
  virtual void Output(const DdsInterface::Ptr dds_interface) final;
  virtual void UpdateModel(const DdsInterface::Ptr dds_interface) final;
  virtual void UpdateRuntimeData() final;

 private:
  // cv::Mat depth_image_;
  Eigen::Vector<float, Eigen::Dynamic> depth_obs_;
  bool debug_vis_ = false;
  double frequency_ = 0.0;
  uint counter_ = 0;
  uint width_ = 0;
  uint height_ = 0;
  double delay_ = 1000.0; // milli seconds

  DepthSubType::SubscriberPtr depth_subscriber_;
  std::chrono::steady_clock::time_point last_update_time_;
};

}  // namespace bitbot

#endif  // !EFC_DEPTH_CAMERA_HPP
