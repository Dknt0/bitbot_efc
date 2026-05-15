#include "bitbot_efc/device/efc_joint_state_pub.h"

namespace bitbot {

constexpr int num_joints = 24;
constexpr std::array<std::string_view, num_joints> joint_names{
    "left_hip_pitch_joint",
    "left_hip_roll_joint",
    "left_hip_yaw_joint",
    "left_knee_joint",
    "left_ankle_pitch_joint",
    "left_ankle_roll_joint",
    "right_hip_pitch_joint",
    "right_hip_roll_joint",
    "right_hip_yaw_joint",
    "right_knee_joint",
    "right_ankle_pitch_joint",
    "right_ankle_roll_joint",
    "waist_joint",
    "left_shoulder_pitch_joint",
    "left_shoulder_roll_joint",
    "left_shoulder_yaw_joint",
    "left_elbow_pitch_joint",
    "left_elbow_yaw_joint",
    "right_shoulder_pitch_joint",
    "right_shoulder_roll_joint",
    "right_shoulder_yaw_joint",
    "right_elbow_pitch_joint",
    "right_elbow_yaw_joint",
    "head_joint",
};

EfcJointStatePub::EfcJointStatePub(const pugi::xml_node& device_node)
    : EfcDevice(device_node) {
  basic_type_ = (uint32_t)BasicDeviceType::USER_DEFINE;
  type_ = (uint32_t)EfcDeviceType::EFC_JOINT_STATE_PUB;
  // monitor_header_.headers = {"joint_state"};
  // monitor_data_.resize(monitor_header_.headers.size());

  joint_state_msg_ = std::make_shared<sensor_msgs::msg::JointState>();
  joint_state_msg_->name().resize(num_joints);
  joint_state_msg_->position().resize(num_joints);
  joint_state_msg_->velocity().resize(num_joints);
  joint_state_msg_->effort().resize(num_joints);
  for (size_t i = 0; i < num_joints; ++i) {
    joint_state_msg_->name()[i] = joint_names[i];
    joint_state_msg_->position()[i] = 0.0;
    joint_state_msg_->velocity()[i] = 0.0;
    joint_state_msg_->effort()[i] = 0.0;
  }

  joint_state_publisher_ = std::make_shared<JointStatePubType>(
      device_node.attribute("domain_id").as_int(),
      device_node.attribute("participant_name").as_string(),
      device_node.attribute("topic_name").as_string());
}

EfcJointStatePub::~EfcJointStatePub() {}

void EfcJointStatePub::Input(const DdsInterface::Ptr dds_interface) {}

void EfcJointStatePub::Output(const DdsInterface::Ptr dds_interface) {
  joint_state_msg_->header().stamp().sec() =
      std::chrono::duration_cast<std::chrono::seconds>(
          std::chrono::system_clock::now().time_since_epoch())
          .count();
  joint_state_msg_->header().stamp().nanosec() =
      std::chrono::duration_cast<std::chrono::nanoseconds>(
          std::chrono::system_clock::now().time_since_epoch())
          .count() %
      1000000000;
  joint_state_msg_->header().frame_id() = "base_link";
  joint_state_publisher_->Publish(joint_state_msg_);
}

void EfcJointStatePub::UpdateModel(const DdsInterface::Ptr dds_interface) {}

void EfcJointStatePub::UpdateRuntimeData() {}

}  // namespace bitbot
