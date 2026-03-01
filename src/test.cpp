#include "common.h"
#include <iostream>
#include "cartridge.hpp"

int main(const int argc, const char** argv) {
  if (argc < 2) {
    std::cout << "Usage: " << argv[0] << " <cartridge_file>" << std::endl;
    return 1;
  }
  return 0;
}
