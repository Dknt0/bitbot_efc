#include "RobotData/RobotDataPubSubTypes.h"
#include "RobotRecvData/RobotRecvDataPubSubTypes.h"
#include "bitbot_efc/dds/dds_pubsub.hpp"

constexpr int pub_domain_id{20};
constexpr std::string_view pub_participant_name{"FakeRobotPublisher"};
constexpr std::string_view pub_topic_name{"RobotDataTopic"};
constexpr int sub_domain_id{21};
constexpr std::string_view sub_participant_name{"FakeRobotSubscriber"};
constexpr std::string_view sub_topic_name{"RobotControlCommandTopic"};
constexpr size_t motor_count{24};

int main() {
  auto publisher = std::make_shared<bitbot::DdsPublisher<RobotDataPubSubType>>(
      pub_domain_id, pub_participant_name.data(), pub_topic_name.data());

  auto subscriber =
      std::make_shared<bitbot::DdsSubscriber<RobotControlCommandPubSubType>>(
          sub_domain_id, sub_participant_name.data(), sub_topic_name.data());

  auto robot_data_msg = std::make_shared<RobotData>();
  size_t counter = 0;

  while (true) {
    if (subscriber->MessageAvailable()) {
      auto cmd_msg = subscriber->GetMessage();
      for (size_t i = 0; i < motor_count; ++i) {
        auto& data_motor = robot_data_msg->motors()[i];
        auto& cmd_motor = cmd_msg->motors()[i];
        float last_position = data_motor.CurrentPosition();

        // Fake dynamics
        data_motor.CurrentVelocity() =
            (cmd_motor.TargetPosition() - last_position) * 500.0f +
            cmd_motor.TargetVelocity();  // 500 Hz update
        data_motor.CurrentPosition() = cmd_motor.TargetPosition();
      }

      if (counter++ % 500 == 0) {
        // 1Hz printout
        std::cout << "Received RobotControlCommand. " << counter << std::endl;
        std::cout << robot_data_msg->motors()[0].CurrentPosition() << ", "
                  << robot_data_msg->motors()[0].CurrentVelocity() << std::endl;
      }
    }
    robot_data_msg->timestamp() = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch())
            .count());
    publisher->Publish(robot_data_msg);

    // 500 Hz
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }

  return 0;
}
