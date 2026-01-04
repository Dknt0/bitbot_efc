#include "ovinf/utils/booster_ankle.hpp"

int main(int argc, char **argv) {
  ovinf::BoosterAnkle<float> ankle({
      .l_bar1 = 0.045,
      .l_rod1 = 0.1783,
      .r_a1 = {-0.0146, 0.0278, 0.184},
      .r_b1_0 = {0.0304, 0.0278, 0.184},
      .r_c1_0 = {-0.0415, 0.0278, 0.0208},
      //
      .l_bar2 = 0.045,
      .l_rod2 = 0.1258,
      .r_a2 = {-0.0146, -0.0278, 0.124},
      .r_b2_0 = {0.0304, -0.0278, 0.124},
      .r_c2_0 = {-0.0415, -0.0278, 0.0208},
      //
      .r_op = {0.0, 0.0, -0.012},
      // .r_op = {0.0, 0.0, 0.0},
  });

  if constexpr (false) {
    // Passed
    auto res = ankle.InverseKinematics(0.0, 0.0);
    std::cout << res.transpose() << std::endl;
  }

  if constexpr (false) {
    // Passed
    auto res = ankle.InverseKinematics(10.0 / 180 * M_PI, 0.0);
    std::cout << res.transpose() / M_PI * 180 << std::endl;
  }

  if constexpr (false) {
    // Passed
    auto res = ankle.InverseKinematics(0.0, 10.0 / 180 * M_PI);
    std::cout << res.transpose() / M_PI * 180 << std::endl;
  }

  if constexpr (true) {
    ankle.ComputeJacobian(0.0, 0.0, 0.0, 0.0);
    std::cout << ankle.J_c_ << std::endl;
  }

  if constexpr (true) {
    auto res = ankle.ForwardKinematics(0.0f, 0.0f);
    std::cout << res.transpose() << std::endl;
  }
  return 0;
}
