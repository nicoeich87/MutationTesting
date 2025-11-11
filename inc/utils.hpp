#ifndef UTILS_HPP
#define UTILS_HPP
#include <cstdint>
#include <iostream>

static constexpr bool debugOutput = false;

// Function to emulate floating-point addition for IEEE754 bit representation
// IEEE754 single-precision floating-point format (32 bits):
// - Bit 31: Sign bit (0 for positive, 1 for negative)
// - Bits 30-23: Exponent (8 bits, biased by 127)
// - Bits 22-0: Mantissa (23 bits, fractional part of the significand)
//
// Representation:
//  -----------------------------------------------------
// | Sign (1 bit) | Exponent (8 bits) | Mantissa (23 bits) |
//  -----------------------------------------------------
// |     S        |     EEEEEEEE      | MMMMMMMMMMMMMMMMMMMMMMMMM |
//  -----------------------------------------------------
// S: Sign bit (1 bit)
//    - 0: Positive
//    - 1: Negative
//
// E: Exponent (8 bits, biased by 127)
//    - Encodes the exponent of the floating-point number.
//    - Actual exponent = Stored exponent - 127 (bias).
//    - Special cases:
//      - All bits 0: Denormalized number or zero.
//      - All bits 1: Infinity or NaN (Not a Number).
//
// M: Mantissa (23 bits, fractional part of the significand)
//    - Represents the precision bits of the number.
//    - An implicit leading 1 is assumed for normalized numbers.
//
// Example:
//  Sign:      0 -> Positive
//  Exponent:  10000001 (129 in decimal, actual exponent = 129 - 127 = 2)
//  Mantissa:  01000000000000000000000 (represents 1.25 in decimal)
//  Value:     +1.25 * 2^2 = +5.0
uint32_t emulateFloatAddition(uint32_t a, uint32_t b) {
  // Extract sign, exponent, and mantissa for both numbers
  uint32_t signA = (a >> 31) & 0x1;
  uint32_t signB = (b >> 31) & 0x1;

  uint32_t expA = (a >> 23) & 0xFF;
  uint32_t expB = (b >> 23) & 0xFF;

  uint32_t mantA = a & 0x7FFFFF;
  uint32_t mantB = b & 0x7FFFFF;

  if constexpr (debugOutput) {
    std::cout << "======================" << std::endl;
    std::cout << "signA: " << signA << std::endl;
    std::cout << "expA: " << expA << std::endl;
    std::cout << "mantA: " << mantA << std::endl;
    std::cout << "======================" << std::endl;
    std::cout << "Plus" << std::endl;
    std::cout << "======================" << std::endl;
    std::cout << "signB: " << signB << std::endl;
    std::cout << "expB: " << expB << std::endl;
    std::cout << "mantB: " << mantB << std::endl;
    std::cout << "======================" << std::endl;
  }

  // ###########################################################
  //  SPECIAL CASE FILTERING(NaN / INFINITY)
  // ###########################################################
  // Handle special cases (infinity, NaN)
  if (expA == 0xFF || expB == 0xFF) {
    if (expA == 0xFF && mantA != 0) // NaN
    {
      return a;
    }
    if (expB == 0xFF && mantB != 0) // NaN
    {
      return b;
    }
    if (expA == 0xFF && expB == 0xFF) // Infinity + Infinity
    {
      if (signA == signB) {
        return a;
      } else {
        return 0xFF800001; // -nan
      }
    } else {
      return (expA == 0xFF) ? a : b; // Infinity + number
    }
  }

  // ###########################################################
  //  OPERAND PREPARATION + EXPONENT ALIGNMENT
  // ###########################################################
  // Handle subnormal numbers (no implicit leading 1)
  if (expA == 0 && mantA != 0) {
    expA = 1; // Treat as exponent -126
  } else if (expA != 0) {
    mantA |= 0x800000; // Add implicit leading 1
  }

  if (expB == 0 && mantB != 0) {
    expB = 1; // Treat as exponent -126
  } else if (expB != 0) {
    mantB |= 0x800000; // Add implicit leading 1
  }

  // Align exponents by shifting the smaller mantissa
  // could be simplyfied to KILL A MUTANT by having only a plain else branch
  // need to keep both branches as we cannot shift by negative amounts -> UB
  if (expA > expB) {
    mantB >>= (expA - expB);
    expB = expA;
  } else if (expB > expA) {
    mantA >>= (expB - expA);
    expA = expB;
  }

  uint32_t resultExp = expA;

  // ###########################################################
  //  SIGNED MANTISSA COMBINE(ADD / SUBTRACT + CANCELLATION)
  // ###########################################################
  // Perform addition or subtraction based on signs
  uint32_t resultMant;
  uint32_t resultSign;
  if (signA == signB) {
    resultMant = mantA + mantB;
    resultSign = signA;
  } else {
    if (mantA > mantB) {
      resultMant = mantA - mantB;
      resultSign = signA;
    } else if (mantB > mantA) {
      resultMant = mantB - mantA;
      resultSign = signB;
    } else {
      resultExp = 0; // Set exponent to zero for exact cancellation (result is zero)
    }
  }

  if constexpr (debugOutput) {
    // result after addition
    std::cout << "======================" << std::endl;
    std::cout << "resultSign: " << resultSign << std::endl;
    std::cout << "resultExp: " << resultExp << std::endl;
    std::cout << "resultMant: " << resultMant << std::endl;
    std::cout << "======================" << std::endl;
  }

  // ###########################################################
  //   NORMALIZATION(OVERFLOW / UNDERFLOW HANDLING)
  // ###########################################################

  // Normalize the result
  while (resultMant >= 0x1000000) // Handle overflow
  {
    resultMant >>= 1;
    if (resultExp < 255) // Prevent overflow to infinity
    {
      resultExp++;
    }
  }
  while (resultMant && resultMant < 0x800000) // Handle underflow
  {
    if (resultExp > 0) // Only normalize if exponent is non-zero
    {
      resultMant <<= 1;
      resultExp--;
    } else {
      // If exponent is zero, result is subnormal or zero
      break;
    }
  }

  // Remove implicit leading 1 for normalized numbers
  if (resultExp != 0) {
    resultMant &= 0x7FFFFF;
  }

  // ###########################################################
  //  REPACK AND FINALIZE(INCLUDING OVERFLOW TO INFINITY)
  // ###########################################################
  // Handle special cases (zero, infinity, NaN)
  if (resultExp >= 255) { // Overflow to infinity
    resultExp = 255;
    resultMant = 0;
  } else if (resultExp == 0) // for simplicity treat all subnormal numbers as zero
  {
    resultMant = 0;
  }

  if constexpr (debugOutput) {
    std::cout << "resultSign: " << resultSign << std::endl;
    std::cout << "resultExp: " << resultExp << std::endl;
    std::cout << "resultMant: " << resultMant << std::endl;
  }

  // Combine sign, exponent, and mantissa into the final result
  uint32_t result = (resultSign << 31) | (resultExp << 23) | resultMant;
  return result;
}
#endif // UTILS_HPP
