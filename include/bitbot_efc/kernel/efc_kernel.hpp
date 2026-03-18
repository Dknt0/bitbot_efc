#ifndef EFC_KERNEL_HPP
#define EFC_KERNEL_HPP

#include <csignal>
#include <thread>

#include "bitbot_efc/bus/efc_bus.h"
#include "bitbot_efc/dds/dds_interface.hpp"
#include "bitbot_kernel/kernel/kernel.hpp"

enum class CifxKernelEvent : uint32_t {
  POWER_ON = 100,
  POWER_ON_FINISH,
};

enum class CifxKernelState : uint32_t {
  POWER_ON = 100,
  POWER_ON_FINISH,
};

namespace bitbot {

template <typename UserData, CTString... cts>
class EfcKernel
    : public KernelTpl<EfcKernel<UserData, cts...>, EfcBus, UserData, cts...> {
 public:
  EfcKernel(std::string config_file)
      : KernelTpl<EfcKernel<UserData, cts...>, EfcBus, UserData, cts...>(
            config_file) {
    std::signal(SIGINT, [](int) {
      Logger().ConsoleLogger()->info("SIGINT received. Stopping kernel...");
      g_running_.store(false);
    });

    pugi::xml_node const& bitbot_node = this->parser_->GetBitbotNode();

    dds_interface_ = std::make_shared<DdsInterface>(bitbot_node);

    this->KernelRegisterEvent(
        "power_on", static_cast<EventId>(CifxKernelEvent::POWER_ON),
        [this](EventValue, UserData&) -> std::optional<StateId> {
          this->logger_->info("joints power on");
          return static_cast<StateId>(CifxKernelState::POWER_ON);
        },
        false);

    this->KernelRegisterEvent(
        "power_on_finish",
        static_cast<EventId>(CifxKernelEvent::POWER_ON_FINISH),
        [this](EventValue, UserData&) -> std::optional<StateId> {
          this->logger_->info("joints power on finish");
          return static_cast<StateId>(CifxKernelState::POWER_ON_FINISH);
        },
        false);

    this->InjectEventsToState(
        static_cast<StateId>(KernelState::IDLE),
        {static_cast<EventId>(CifxKernelEvent::POWER_ON)});

    this->KernelRegisterState(
        "power on", static_cast<StateId>(CifxKernelState::POWER_ON),
        [this](const bitbot::KernelInterface& kernel, auto& extra_data,
               UserData& user_data) {
          if (dds_interface_->MotorReset()) {
            Logger().ConsoleLogger()->info("Motors reset command sent.");
            this->EmitEvent(
                static_cast<EventId>(CifxKernelEvent::POWER_ON_FINISH), 0);
          }
        },
        {static_cast<EventId>(
            static_cast<EventId>(CifxKernelEvent::POWER_ON_FINISH))});

    this->KernelRegisterState(
        "power on finish",
        static_cast<StateId>(CifxKernelState::POWER_ON_FINISH),
        [this](const bitbot::KernelInterface& kernel, auto& extra_data,
               UserData& user_data) {},
        {static_cast<EventId>(KernelEvent::START)});

    this->busmanager_.SetInterface(dds_interface_);
  }

  ~EfcKernel() = default;

 public:
  void doStart() {
    if (dds_interface_->MotorCostomMode()) {
      Logger().ConsoleLogger()->info(
          "Motors set to custom mode. The robot is functional.");
    } else {
      Logger().ConsoleLogger()->info("Motor not enabled. Testing mode.");
    }

    Logger().ConsoleLogger()->info("Kernel started.");
  }

  void doRun() {
    // Logger().ConsoleLogger()->info("Once.");
    std::chrono::high_resolution_clock::time_point this_time =
        std::chrono::high_resolution_clock::now();
    std::chrono::high_resolution_clock::time_point last_time = this_time;
    std::chrono::high_resolution_clock::time_point end_time = this_time;

    Logger().ConsoleLogger()->info("Waiting for the first message...");
    dds_interface_->WaitingForSystemReady();
    // TODO: Find the bug
    if (!g_running_.load()) {
      Logger().ConsoleLogger()->error("System not ready. Exiting.");
      std::exit(1);
    }

    this->busmanager_.UpdateDevices();
    Logger().ConsoleLogger()->info("System initialized.");

    while (!this->kernel_config_data_.stop_flag && g_running_.load()) {
      this_time = std::chrono::high_resolution_clock::now();

      this->kernel_runtime_data_.periods_count++;
      this->kernel_runtime_data_.period =
          std::chrono::duration_cast<std::chrono::nanoseconds>(this_time -
                                                               last_time)
              .count() /
          1e6;
      last_time = this_time;

      this->HandleEvents();
      this->KernelLoopTask();
      this->KernelPrivateLoopEndTask();

      end_time = std::chrono::high_resolution_clock::now();
      this->kernel_runtime_data_.process_time =
          std::chrono::duration_cast<std::chrono::nanoseconds>(end_time -
                                                               this_time)
              .count() /
          1e6;

      auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                         std::chrono::high_resolution_clock::now() - this_time)
                         .count();
      if (elapsed < 2000) [[likely]] {
        std::this_thread::sleep_for(std::chrono::microseconds(2000 - elapsed));
      } else {
        Logger().ConsoleLogger()->warn("Kernel loop over time: {} us", elapsed);
      }
    }

    dds_interface_->ShutDown();
  }

 private:
  DdsInterface::Ptr dds_interface_;
};
}  // namespace bitbot

#endif  // !EFC_KERNEL_HPP
