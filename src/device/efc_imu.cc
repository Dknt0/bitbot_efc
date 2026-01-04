#include "bitbot_efc/device/efc_imu.h"

#include <Eigen/Geometry>

namespace bitbot {

EfcImu::EfcImu(pugi::xml_node const& device_node) : EfcDevice(device_node) {
  basic_type_ = (uint32_t)BasicDeviceType::IMU;
  type_ = (uint32_t)EfcDeviceType::EFC_IMU;

  monitor_header_.headers = {"roll",  "pitch",  "yaw",    "acc_x", "acc_y",
                             "acc_z", "gyro_x", "gyro_y", "gyro_z"};
  monitor_data_.resize(monitor_header_.headers.size());
}

EfcImu::~EfcImu() {}

void EfcImu::Input(const DdsInterface::Ptr dds_interface) {
  auto low_state = dds_interface->GetRobotData();

  // roll_ = low_state->imu_state.rpy[0];
  // pitch_ = low_state->imu_state.rpy[1];
  // yaw_ = low_state->imu_state.rpy[2];
  //
  // acc_x_ = low_state->imu_state.acc[0];
  // acc_y_ = low_state->imu_state.acc[1];
  // acc_z_ = low_state->imu_state.acc[2];
  //
  // gyro_x_ = low_state->imu_state.gyro[0];
  // gyro_y_ = low_state->imu_state.gyro[1];
  // gyro_z_ = low_state->imu_state.gyro[2];
}

void EfcImu::Output(const DdsInterface::Ptr) {}

void EfcImu::UpdateRuntimeData() {
  constexpr double rad2deg = 180.0 / M_PI;

  monitor_data_[0] = rad2deg * roll_;
  monitor_data_[1] = rad2deg * pitch_;
  monitor_data_[2] = rad2deg * yaw_;
  monitor_data_[3] = acc_x_;
  monitor_data_[4] = acc_y_;
  monitor_data_[5] = acc_z_;
  monitor_data_[6] = gyro_x_;
  monitor_data_[7] = gyro_y_;
  monitor_data_[8] = gyro_z_;
}

void EfcImu::UpdateModel(const DdsInterface::Ptr dds_interface) {}

}  // namespace bitbot
