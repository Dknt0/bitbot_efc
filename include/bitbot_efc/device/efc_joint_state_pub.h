#ifndef EFC_JOINT_STATE_PUB_HPP
#define EFC_JOINT_STATE_PUB_HPP

#include <Eigen/Core>
#include <chrono>

#include "JointState/JointStatePubSubTypes.h"
#include "bitbot_efc/device/efc_device.hpp"

namespace bitbot {

class EfcJointStatePub final : public EfcDevice {
  using JointStatePubType =
      DdsPublisher<sensor_msgs::msg::JointStatePubSubType>;

 public:
  EfcJointStatePub(const pugi::xml_node& device_node);
  ~EfcJointStatePub();

  JointStatePubType::MsgPtr GetJoinstStateMsg() { return joint_state_msg_; }

 private:
  virtual void Input(const DdsInterface::Ptr dds_interface) final;
  virtual void Output(const DdsInterface::Ptr dds_interface) final;
  virtual void UpdateModel(const DdsInterface::Ptr dds_interface) final;
  virtual void UpdateRuntimeData() final;

 private:
  JointStatePubType::MsgPtr joint_state_msg_;
  JointStatePubType::PublisherPtr joint_state_publisher_;
};

}  // namespace bitbot

#endif  // !EFC_JOINT_STATE_PUB_HPP
