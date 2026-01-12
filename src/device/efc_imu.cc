#include "bitbot_efc/device/efc_imu.h"

#include <Eigen/Geometry>

namespace bitbot {

EfcImu::EfcImu(pugi::xml_node const& device_node) : EfcDevice(device_node) {
  basic_type_ = (uint32_t)BasicDeviceType::IMU;
  type_ = (uint32_t)EfcDeviceType::EFC_IMU;

  monitor_header_.headers = {"roll",  "pitch",  "yaw",    "acc_x", "acc_y",
                             "acc_z", "gyro_x", "gyro_y", "gyro_z"};
  monitor_data_.resize(monitor_header_.headers.size());
  ConfigParser::ParseAttribute2ui(dds_imu_index_,
                                  device_node.attribute("dds_imu_index"));
}

EfcImu::~EfcImu() {}

void EfcImu::Input(const DdsInterface::Ptr dds_interface) {
  auto const& this_imu = dds_interface->GetRobotData()->imu()[dds_imu_index_];

  roll_ = this_imu.Roll();
  pitch_ = this_imu.Pitch();
  yaw_ = this_imu.Yaw();

  acc_x_ = this_imu.A_x();
  acc_y_ = this_imu.A_y();
  acc_z_ = this_imu.A_z();

  gyro_x_ = this_imu.W_x();
  gyro_y_ = this_imu.W_y();
  gyro_z_ = this_imu.W_z();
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
