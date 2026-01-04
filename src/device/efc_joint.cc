#include "bitbot_efc/device/efc_joint.h"

namespace bitbot {

EfcJoint::EfcJoint(const pugi::xml_node& device_node) : EfcDevice(device_node) {
  basic_type_ = (uint32_t)BasicDeviceType::MOTOR;
  type_ = (uint32_t)EfcDeviceType::EFC_JOINT;

  monitor_header_.headers = {
      "mode",    "tar_q", "p_gain", "d_gain",
      "tar_tau", "act_q", "act_dq", "act_tau",
  };
  monitor_data_.resize(monitor_header_.headers.size());

  target_position_ = 0.0;

  ConfigParser::ParseAttribute2b(enable_, device_node.attribute("enable"));
  ConfigParser::ParseAttribute2ui(dds_joint_index_,
                                  device_node.attribute("dds_joint_index"));

  std::string mode_str;
  ConfigParser::ParseAttribute2s(mode_str, device_node.attribute("mode"));
  if (mode_str == "SP") {
    joint_type_ = EfcJointType::SerialPosition;
  } else if (mode_str == "ST") {
    joint_type_ = EfcJointType::SerialTorque;
  } else if (mode_str == "PP") {
    joint_type_ = EfcJointType::ParallelPosition;
  } else if (mode_str == "PT") {
    joint_type_ = EfcJointType::ParallelTorque;
  } else if (mode_str == "PFPH") {
    joint_type_ = EfcJointType::ParallelPTHybrid;
  } else {
    // RCLCPP_ERROR(rclcpp::get_logger("bitbot_efc"),
    //              "Invalid joint mode: %s. Defaulting to NONE.",
    //              mode_str.c_str());
    joint_type_ = EfcJointType::NONE;
  }
}

EfcJoint::~EfcJoint() {}

void EfcJoint::Input(const DdsInterface::Ptr dds_interface) {
  auto low_state = dds_interface->GetRobotData();
  // switch (joint_type_) {
  //   case EfcJointType::SerialPosition:
  //   case EfcJointType::SerialTorque:
  //     actual_position_ = low_state->motor_state_serial[ros_joint_index_].q;
  //     actual_velocity_ = low_state->motor_state_serial[ros_joint_index_].dq;
  //     actual_torque_ =
  //     low_state->motor_state_serial[ros_joint_index_].tau_est; break;
  //   case EfcJointType::ParallelPosition:
  //   case EfcJointType::ParallelTorque:
  //   case EfcJointType::ParallelPTHybrid:
  //     actual_position_ = low_state->motor_state_parallel[ros_joint_index_].q;
  //     actual_velocity_ =
  //     low_state->motor_state_parallel[ros_joint_index_].dq; actual_torque_ =
  //         low_state->motor_state_parallel[ros_joint_index_].tau_est;
  //     break;
  //   default:
  //     break;
  // }
}

void EfcJoint::Output(const DdsInterface::Ptr dds_interface) {
  if (!enable_) {
    return;
  }

  auto low_cmd = dds_interface->GetRobotData();

  // switch (joint_type_) {
  //   case EfcJointType::SerialPosition:
  //   case EfcJointType::ParallelPosition:
  //     low_cmd.motor_cmd[ros_joint_index_].q = target_position_;
  //     low_cmd.motor_cmd[ros_joint_index_].kp = p_gain_;
  //     low_cmd.motor_cmd[ros_joint_index_].kd = d_gain_;
  //     low_cmd.motor_cmd[ros_joint_index_].tau = 0.0;
  //     break;
  //   case EfcJointType::SerialTorque:
  //   case EfcJointType::ParallelTorque:
  //     low_cmd.motor_cmd[ros_joint_index_].tau = target_torque_;
  //     low_cmd.motor_cmd[ros_joint_index_].kp = 0.0;
  //     low_cmd.motor_cmd[ros_joint_index_].kd = 0.0;
  //     break;
  //   case EfcJointType::ParallelPTHybrid:
  //     low_cmd.motor_cmd[ros_joint_index_].q = target_position_;
  //     low_cmd.motor_cmd[ros_joint_index_].kp = p_gain_;
  //     low_cmd.motor_cmd[ros_joint_index_].kd = d_gain_;
  //     low_cmd.motor_cmd[ros_joint_index_].tau = target_torque_;
  //     break;
  //   default:
  //     break;
  // }
}

void EfcJoint::UpdateRuntimeData() {
  constexpr double rad2deg = 180.0 / M_PI;

  monitor_data_[0] = (int)joint_type_;
  monitor_data_[1] = rad2deg * target_position_;
  monitor_data_[2] = p_gain_;
  monitor_data_[3] = d_gain_;
  monitor_data_[4] = target_torque_;
  monitor_data_[5] = rad2deg * actual_position_;
  monitor_data_[6] = actual_velocity_;
  monitor_data_[7] = actual_torque_;
}

void EfcJoint::UpdateModel(const DdsInterface::Ptr dds_interface) {
  // auto& low_cmd = dds_interface->GetLowCommand();
  // // Set command type from ankle joint type
  // if (ros_joint_index_ == 22) {
  //   if (joint_type_ == EfcJointType::ParallelPosition ||
  //       joint_type_ == EfcJointType::ParallelTorque ||
  //       joint_type_ == EfcJointType::ParallelPTHybrid)
  //     low_cmd.cmd_type = efc_interface::msg::LowCmd::CMD_TYPE_PARALLEL;
  //   else
  //     low_cmd.cmd_type = efc_interface::msg::LowCmd::CMD_TYPE_SERIAL;
  // }
  //
  // low_cmd.motor_cmd[ros_joint_index_].mode = 0;
  // low_cmd.motor_cmd[ros_joint_index_].q = 0.0;
  // low_cmd.motor_cmd[ros_joint_index_].dq = 0.0;
  // low_cmd.motor_cmd[ros_joint_index_].tau = 0.0;
  // low_cmd.motor_cmd[ros_joint_index_].kd = 0.0;
  // low_cmd.motor_cmd[ros_joint_index_].kd = 0.0;
  // low_cmd.motor_cmd[ros_joint_index_].weight = 0.0;
}

}  // namespace bitbot
