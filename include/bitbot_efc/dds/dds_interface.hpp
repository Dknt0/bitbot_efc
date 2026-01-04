#ifndef DDS_INTERFACE_HPP
#define DDS_INTERFACE_HPP

#include <map>
#include <pugixml.hpp>
#include <thread>

#include "RobotData/RobotDataPubSubTypes.h"
#include "RobotRecvData/RobotRecvDataPubSubTypes.h"
#include "bitbot_efc/dds/dds_pubsub.hpp"

namespace bitbot {

using namespace std::chrono_literals;

class DdsInterface {
  using SubscriberType = DdsSubscriber<RobotDataPubSubType>;
  using PublisherType = DdsPublisher<RobotControlCommandPubSubType>;

 public:
  using Ptr = std::shared_ptr<DdsInterface>;
  DdsInterface(const pugi::xml_node& config_node) {
    pugi::xml_node publisher_node = config_node.child("publisher");
    pugi::xml_node subscriber_node = config_node.child("subscriber");
    int pub_domain_id = publisher_node.attribute("domain_id").as_int();
    std::string pub_participant_name =
        publisher_node.attribute("participant_name").as_string();
    std::string pub_topic_name =
        publisher_node.attribute("topic_name").as_string();
    int sub_domain_id = subscriber_node.attribute("domain_id").as_int();
    std::string sub_participant_name =
        subscriber_node.attribute("participant_name").as_string();
    std::string sub_topic_name =
        subscriber_node.attribute("topic_name").as_string();

    robot_data_subscriber_ =
        std::make_shared<bitbot::DdsSubscriber<RobotDataPubSubType>>(
            sub_domain_id, sub_participant_name, sub_topic_name);
    ctrl_cmd_publisher_ =
        std::make_shared<bitbot::DdsPublisher<RobotControlCommandPubSubType>>(
            pub_domain_id, pub_participant_name, pub_topic_name);
    ctrl_cmd_msg_ = std::make_shared<RobotControlCommand>();
  }

  ~DdsInterface() {}

  void PublishJointCommand() { ctrl_cmd_publisher_->Publish(ctrl_cmd_msg_); }

  SubscriberType::MsgPtr GetRobotData() { return robot_data_msg_; }

  void UpdateRobotData() {
    robot_data_msg_ = robot_data_subscriber_->GetMessage();
  }

  PublisherType::MsgPtr GetCtrlCmd() { return ctrl_cmd_msg_; }

  void WaitingForSystemReady() {
    while (!robot_data_subscriber_->MessageAvailable()) {
      std::this_thread::sleep_for(100ms);
    }

    system_ready_.store(true);
  }

  bool EnterDampingMode() { return true; }

  bool EnterCustomMode() { return true; }

 private:
  // DDS members
  SubscriberType::SubscriberPtr robot_data_subscriber_;
  PublisherType::PublisherPtr ctrl_cmd_publisher_;

  SubscriberType::MsgPtr robot_data_msg_{nullptr};
  PublisherType::MsgPtr ctrl_cmd_msg_{nullptr};

  std::atomic_bool system_ready_{false};
};

}  // namespace bitbot

#endif  // !EFC_NODE_HPP
