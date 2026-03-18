#include "user_func.hpp"

int main(int argc, char** argv) {
  MakeBitbotEverywhere everyone(
      "/home/huahui/Project/efc_depth/config/efc.xml",
      "/home/huahui/Project/efc_depth/config/efc.yaml");
  everyone.WillMake();
  everyone.BeMaking();
  everyone.HaveMade();
  return 0;
}
