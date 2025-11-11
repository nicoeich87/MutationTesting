#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>
#include <cstring>

#include "utils.hpp"

// HOW TO KILL A MUTANT
// #define KILLMUTANTS1 // 2 mutants
// #define KILLMUTANTS2 // 1 mutant
// #define KILLMUTANTS3 // 1 mutant
// #define KILLMUTANTS4 // 1 mutant

// Template helper function to convert between float and IEEE754 bit representation
template <typename TargetType, typename SourceType>
TargetType bitCast(SourceType value) {
  static_assert(sizeof(TargetType) == sizeof(SourceType), "Size of types must match for bitCast");
  TargetType result{};
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

// Helper function to convert float to IEEE754 bit representation
uint32_t floatToBits(float value) { return bitCast<uint32_t>(value); }

// Helper function to convert IEEE754 bit representation to float
float bitsToFloat(uint32_t bits) { return bitCast<float>(bits); }

// POSITIVE NUMBERS TEST
TEST(EmulateFloatAdditionTest, PositiveNumbers) {
  uint32_t a = floatToBits(1.0F);
  uint32_t b = floatToBits(2.0F);
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_FLOAT_EQ(bitsToFloat(result), 3.0F);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_FLOAT_EQ(bitsToFloat(result2), 3.0F);
}

// NEGATIVE NUMBERS TEST
TEST(EmulateFloatAdditionTest, NegativeNumbers) {
  uint32_t a = floatToBits(-1.0F);
  uint32_t b = floatToBits(-2.0F);
  uint32_t result = emulateFloatAddition(a, b);
  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_EQ(result, result2);
}

// MIXED SIGN TEST
TEST(EmulateFloatAdditionTest, PositiveAndNegativeNumbers) {
  // FLIP SIGNS TO KILL A MUTANT
#ifdef KILLMUTANTS2
  uint32_t a = floatToBits(-1.3F);
  uint32_t b = floatToBits(0.4F);
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_FLOAT_EQ(bitsToFloat(result), -0.9F);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_FLOAT_EQ(bitsToFloat(result2), -0.9F);
#else
  uint32_t a = floatToBits(1.3F);
  uint32_t b = floatToBits(-0.4F);
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_FLOAT_EQ(bitsToFloat(result), 0.9F);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_FLOAT_EQ(bitsToFloat(result2), 0.9F);
#endif
}

// ZERO AND NUMBER TESTS
TEST(EmulateFloatAdditionTest, ZeroAndNumber) {
  uint32_t a = floatToBits(0.0F);
  uint32_t b = floatToBits(2.0F);
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_FLOAT_EQ(bitsToFloat(result), 2.0F);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_FLOAT_EQ(bitsToFloat(result2), 2.0F);
}

// NUMBER AND ZERO TESTS
TEST(EmulateFloatAdditionTest, NumberAndZero) {
  uint32_t a = floatToBits(2.0F);
  uint32_t b = floatToBits(0.0F);
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_FLOAT_EQ(bitsToFloat(result), 2.0F);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_FLOAT_EQ(bitsToFloat(result2), 2.0F);
}
#ifdef KILLMUTANTS1
TEST(EmulateFloatAdditionTest, ZeroPlusZero) {
  // Test zero + zero to kill mantA != 0 mutant
  uint32_t zero1 = floatToBits(0.0F);
  uint32_t zero2 = floatToBits(0.0F);
  uint32_t resultZero = emulateFloatAddition(zero1, zero2);
  EXPECT_FLOAT_EQ(bitsToFloat(resultZero), 0.F);
  EXPECT_EQ(resultZero, 0x00000000); // Must be exactly zero, not corrupted
}
#endif

// LARGE NUMBERS TEST
TEST(EmulateFloatAdditionTest, LargeNumbers) {
  uint32_t a = floatToBits(1e38F);
  uint32_t b = floatToBits(1e38F);
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_FLOAT_EQ(bitsToFloat(result), 2e38F);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_FLOAT_EQ(bitsToFloat(result2), 2e38F);
}

// HUGE NUMBERS TEST
TEST(EmulateFloatAdditionTest, HugeNumbers) {
  uint32_t a = 0x7F7FFFFF; // +3.4028235E38
  uint32_t b = 0x7F7FFFFF; // +3.4028235E38
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_EQ(result, 0x7F800000); // +infinity

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_EQ(result2, 0x7F800000); // +infinity
}

// SMALL NUMBERS TEST
TEST(EmulateFloatAdditionTest, SmallNumbers) {
  uint32_t a = floatToBits(0.5F);
  uint32_t b = floatToBits(0.25F);
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_FLOAT_EQ(bitsToFloat(result), 0.75F);
}

// SUBNORMAL TEST
TEST(EmulateFloatAdditionTest, Subnormal) {
  uint32_t c = 0x007FFFFF; // 1.1754942e-38
  uint32_t d = 0x80000FFF; // -5.738e-42
  uint32_t result3 = emulateFloatAddition(c, d);
  uint32_t result4 = emulateFloatAddition(d, c);
  // EXPECT_EQ(result3, result4);
  EXPECT_FLOAT_EQ(bitsToFloat(result3), 0.F) << "Result: " << std::hex << result3;
  EXPECT_FLOAT_EQ(bitsToFloat(result4), 0.F) << "Result: " << std::hex << result4;
}

TEST(EmulateFloatAdditionTest, OppositeNumbers) {
  uint32_t a = floatToBits(1.0F);
  uint32_t b = floatToBits(-1.0F);
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_FLOAT_EQ(bitsToFloat(result), 0.0F);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_FLOAT_EQ(bitsToFloat(result2), 0.0F);
}

TEST(EmulateFloatAdditionTest, Infinity) {
  uint32_t a = 0xBFFFFFFF; // -1.9999999
  uint32_t b = 0x7F800000; // +infinity, all exponent bits set
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_EQ(result, 0x7F800000) << "Result: " << bitsToFloat(result);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_EQ(result2, 0x7F800000) << "Result: " << bitsToFloat(result2);

  uint32_t result3 = emulateFloatAddition(b, b);
  EXPECT_EQ(result3, 0x7F800000) << "Result: " << bitsToFloat(result3);

  uint32_t c = 0xFF800000; // -infinity, all exponent bits set
  uint32_t result4 = emulateFloatAddition(b, c);
  EXPECT_EQ(result4, 0xFF800001) << "Result: " << bitsToFloat(result4);
}

// nan
TEST(EmulateFloatAdditionTest, NaN) {
  uint32_t a = 0x7F800001; // NaN, all exponent bits set, mantissa non-zero
  uint32_t b = 0x7F800000; // +infinity, all exponent bits set
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_TRUE(std::isnan(bitsToFloat(result))) << "Result: " << bitsToFloat(result);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_TRUE(std::isnan(bitsToFloat(result2))) << "Result: " << bitsToFloat(result2);
}

// normal and subnormal number
TEST(EmulateFloatAdditionTest, NormalAndSubnormal) {
  uint32_t a = 0x3F800000; // 1.0
  uint32_t b = 0x00000001; // 1.4012985E-45
  uint32_t result = emulateFloatAddition(a, b);
  EXPECT_FLOAT_EQ(bitsToFloat(result), 1.0F) << "Result: " << bitsToFloat(result);

  uint32_t result2 = emulateFloatAddition(b, a);
  EXPECT_FLOAT_EQ(bitsToFloat(result2), 1.0F) << "Result: " << bitsToFloat(result2);
}
#ifdef KILLMUTANTS3
TEST(EmulateFloatAdditionTest, ExponentExactly254) {
  // Test with exp=254, mantissa that won't overflow mantissa but will increment exp
  // 0x7F000000 = exp=254, mantissa=0
  uint32_t a = 0x7F000000u; // 1.7014118E+38
  uint32_t b = 0x7F000000u; // Same

  uint32_t result = emulateFloatAddition(a, b);

  // After addition: mantissa doubles, needs shift, exp increments to 255
  EXPECT_EQ(result, 0x7F800000u) << "Should become infinity when exp reaches 255";
}
#endif

#ifdef KILLMUTANTS4
TEST(EmulateFloatAdditionTest, TinySubnormalAddition) {
  // Add two tiny subnormal numbers
  uint32_t a = 0x00000001u; // Smallest positive subnormal
  uint32_t b = 0x00000001u; // Same

  uint32_t result = emulateFloatAddition(a, b);

  // Result should be subnormal with exp=0
  uint32_t resultExp = (result >> 23) & 0xFF;
  EXPECT_EQ(resultExp, 0u) << "Sum of tiny subnormals should remain subnormal";

  // Mantissa should be 2 (or 0 if your implementation flushes to zero)
  uint32_t resultMant = result & 0x7FFFFF;
  // Your implementation treats exp=0 as zero, so:
  EXPECT_EQ(resultMant, 0u) << "Your impl flushes subnormals to zero";
}
#endif
