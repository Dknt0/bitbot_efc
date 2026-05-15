#ifndef EFC_BUS_H
#define EFC_BUS_H

#include "bitbot_efc/dds/dds_interface.hpp"
#include "bitbot_efc/device/efc_depth_camera.hpp"
#include "bitbot_efc/device/efc_device.hpp"
#include "bitbot_efc/device/efc_imu.h"
#include "bitbot_efc/device/efc_joint.h"
#include "bitbot_efc/device/efc_joint_state_pub.h"
#include "bitbot_kernel/bus/bus_manager.hpp"

namespace bitbot {
class EfcBus : public BusManagerTpl<EfcBus, EfcDevice> {
 public:
  EfcBus();
  ~EfcBus();

  void WriteBus();
  void ReadBus();
  void UpdateDevices();

  inline void SetInterface(const DdsInterface::Ptr dds_interface) {
    dds_interface_ = dds_interface;
  }

 protected:
  void doConfigure(const pugi::xml_node& bus_node);
  void doRegisterDevices();

 private:
  DdsInterface::Ptr dds_interface_;
};
}  // namespace bitbot

#endif  // !EFC_BUS_H
