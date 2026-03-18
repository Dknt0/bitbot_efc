#include "user_func.hpp"

int main(int argc, char** argv) {
  MakeBitbotEverywhere everyone(
      "/home/ivan/Project/bitbot_efc/config/efc.xml",
      "/home/ivan/Project/bitbot_efc/config/efc.yaml");
  everyone.WillMake();
  everyone.BeMaking();
  everyone.HaveMade();
  return 0;
}
