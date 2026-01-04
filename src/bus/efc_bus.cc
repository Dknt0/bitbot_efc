#include "bitbot_efc/bus/efc_bus.h"

namespace bitbot {

EfcBus::EfcBus() {}

EfcBus::~EfcBus() {}

void EfcBus::doConfigure(const pugi::xml_node& bus_node) {
  CreateDevices(bus_node);
}

void EfcBus::doRegisterDevices() {
  static DeviceRegistrar<EfcDevice, EfcJoint> efc_joint(
      (uint32_t)EfcDeviceType::EFC_JOINT, "EfcJoint");
  static DeviceRegistrar<EfcDevice, EfcImu> efc_imu(
      (uint32_t)EfcDeviceType::EFC_IMU, "EfcImu");
}

void EfcBus::WriteBus() {
  for (auto& device : devices_) {
    device->Output(dds_interface_);
  }
  dds_interface_->PublishJointCommand();
}

void EfcBus::ReadBus() {
  dds_interface_->UpdateRobotData();
  for (auto& device : devices_) {
    device->Input(dds_interface_);
  }
}

void EfcBus::UpdateDevices() {
  for (auto& device : devices_) {
    device->UpdateModel(dds_interface_);
  }
}

}  // namespace bitbot
