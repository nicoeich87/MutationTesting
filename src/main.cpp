#include "utils.hpp"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>

// Helper function to print float from IEEE754 bit representation
void printFloat(uint32_t bits) {
  float value;
  std::memcpy(&value, &bits, sizeof(value));
  std::cout << value << " (0x" << std::hex << bits << std::dec << ")" << std::endl;
}

int main() {
  uint32_t a = 0x3F800000; // 1.0 in IEEE754
  uint32_t b = 0x40000000; // 2.0 in IEEE754

  uint32_t result = emulateFloatAddition(a, b);

  std::cout << "Result: ";
  printFloat(result);

  return 0;
}
