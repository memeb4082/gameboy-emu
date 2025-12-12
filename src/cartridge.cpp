#include <cartridge.hpp>


Cartridge::Cartridge(const char* filename) {
  std::ifstream t;
  t.open(filename);
  data = std::vector<unsigned char>((std::istreambuf_iterator<char>(t)), std::istreambuf_iterator<char>());
  while (t.good()){
    char c = t.get();
    data.push_back(c);
  }
  if (!get_checksum_valid()) {
    std::cerr << "Warning: Cartridge checksum invalid!" << std::endl;
  }
}

std::string Cartridge::get_title() const {
  std::string title;
  for (size_t i = 0x134; i <= 0x143 && i < data.size(); i++) {
    title += data[i];
  }
  return title;
}

std::string Cartridge::get_manufacturer_code() const {
  std::string code;
  for (size_t i = 0x13F; i <= 0x142 && i < data.size(); i++) {
    code += data[i];
  }
  return code;
}

std::string Cartridge::get_cgb_flag() const {
  if (data.size() <= 0x143) return "Unknown";
  switch (data[0x143]) {
    case 0x80:
      return "Supports CGB functions, backwards compatible";
    case 0xC0:
      return "CGB only";
    default:
      return "No CGB support";
  }
} 

std::string Cartridge::get_sgb_flag() const {
  if (data.size() <= 0x146) return "Unknown";
  if (data[0x146] == 0x03) {
    return "Supports SGB functions";
  } else {
    return "No SGB support";
  }
}

// checksum validation
bool Cartridge::get_checksum_valid() const {
  unsigned char checksum = 0;
  for (size_t i = 0x134; i <= 0x14C && i < data.size(); i++) {
    checksum = checksum - data[i] - 1;
  }
  return checksum == data[0x14D];
}

