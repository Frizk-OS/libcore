/*
 *  Licensed to the Apache Software Foundation (ASF) under one or more
 *  contributor license agreements.  See the NOTICE file distributed with
 *  this work for additional information regarding copyright ownership.
 *  The ASF licenses this file to You under the Apache License, Version 2.0
 *  (the "License"); you may not use this file except in compliance with
 *  the License.  You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#include "cbigint.h"
#include "libcore_rust.h"

#include <string.h>

static constexpr uint64_t kMantissaMask = 0x000FFFFFFFFFFFFFULL;
static constexpr uint64_t kExponentMask = 0x7FF0000000000000ULL;
static constexpr uint64_t kNormalMask   = 0x0010000000000000ULL;
static constexpr uint64_t kSignMask     = 0x8000000000000000ULL;
static constexpr int32_t  kDoubleExpOffset = 1075;

static constexpr uint32_t kFloatMantissaMask = 0x007FFFFFU;
static constexpr uint32_t kFloatExponentMask = 0x7F800000U;
static constexpr uint32_t kFloatNormalMask   = 0x00800000U;
static constexpr int32_t  kFloatExpOffset    = 150;

static inline uint64_t makeDoubleBits(uint64_t normalizedM, int32_t e) {
    return (normalizedM & kMantissaMask) | (((uint64_t)(e + kDoubleExpOffset)) << 52);
}

int32_t simpleAddHighPrecision(uint64_t* arg1, int32_t length, uint64_t arg2) {
    return libcore_rust_bigint_simple_add(arg1, length, arg2);
}

int32_t addHighPrecision(uint64_t* arg1, int32_t length1, uint64_t* arg2, int32_t length2) {
    return libcore_rust_bigint_add(arg1, length1, arg2, length2);
}

void subtractHighPrecision(uint64_t* arg1, int32_t length1, uint64_t* arg2, int32_t length2) {
    libcore_rust_bigint_sub(arg1, length1, arg2, length2);
}

void multiplyHighPrecision(uint64_t* arg1, int32_t length1, uint64_t* arg2, int32_t length2,
                           uint64_t* result, int32_t length) {
    libcore_rust_bigint_mul(arg1, length1, arg2, length2, result, length);
}

uint32_t simpleAppendDecimalDigitHighPrecision(uint64_t* arg1, int32_t length, uint64_t digit) {
    return libcore_rust_bigint_append_dec_digit(arg1, length, digit);
}

void simpleShiftLeftHighPrecision(uint64_t* arg1, int32_t length, int32_t arg2) {
    libcore_rust_bigint_shl(arg1, length, arg2);
}

int32_t highestSetBit(uint64_t* y) {
    return libcore_rust_bigint_highest_bit(y, 1);
}

int32_t lowestSetBit(uint64_t* y) {
    return libcore_rust_bigint_lowest_bit(y, 1);
}

int32_t highestSetBitHighPrecision(uint64_t* arg, int32_t length) {
    return libcore_rust_bigint_highest_bit(arg, length);
}

int32_t lowestSetBitHighPrecision(uint64_t* arg, int32_t length) {
    return libcore_rust_bigint_lowest_bit(arg, length);
}

int32_t compareHighPrecision(uint64_t* arg1, int32_t length1, uint64_t* arg2, int32_t length2) {
    return libcore_rust_bigint_compare(arg1, length1, arg2, length2);
}

jdouble toDoubleHighPrecision(uint64_t* arg, int32_t length) {
    while (length > 0 && arg[length - 1] == 0) {
        --length;
    }

    if (length == 0) {
        return 0.0;
    }
    if (length > 16) {
        return cbigint_bits_to_double(kExponentMask);
    }

    uint64_t bits = 0;
    if (length == 1) {
        int32_t highBit = highestSetBit(arg);
        if (highBit <= 53) {
            int32_t shift = 53 - highBit;
            uint64_t mantissa = *arg << shift;
            bits = makeDoubleBits(mantissa, -shift);
        } else {
            int32_t shift = highBit - 53;
            uint64_t mantissa = *arg >> shift;
            bits = makeDoubleBits(mantissa, shift);
            uint32_t test = (uint32_t)((*arg << (11 - shift)) & 0x7FFULL);
            if (test > 0x400U || ((test == 0x400U) && (mantissa & 1ULL))) {
                bits += 1ULL;
            }
        }
    } else {
        int32_t highBit = highestSetBit(arg + (--length));
        if (highBit <= 53) {
            int32_t shift = 53 - highBit;
            uint64_t mantissa = (shift > 0)
                ? ((arg[length] << shift) | (arg[length - 1] >> (64 - shift)))
                : arg[length];
            bits = makeDoubleBits(mantissa, length * 64 - shift);

            uint64_t test64 = arg[--length] << shift;
            if (test64 > kSignMask || ((test64 == kSignMask) && (mantissa & 1ULL))) {
                bits += 1ULL;
            } else if (test64 == kSignMask) {
                while (--length >= 0) {
                    if (arg[length] != 0) {
                        bits += 1ULL;
                        break;
                    }
                }
            }
        } else {
            int32_t shift = highBit - 53;
            uint64_t mantissa = arg[length] >> shift;
            bits = makeDoubleBits(mantissa, length * 64 + shift);

            uint32_t test = (uint32_t)((arg[length] << (11 - shift)) & 0x7FFULL);
            if (test > 0x400U || ((test == 0x400U) && (mantissa & 1ULL))) {
                bits += 1ULL;
            } else if (test == 0x400U) {
                while (length > 0) {
                    if (arg[--length] != 0) {
                        bits += 1ULL;
                        break;
                    }
                }
            }
        }
    }

    return cbigint_bits_to_double(bits);
}

int32_t timesTenToTheEHighPrecision(uint64_t* result, int32_t length, jint e) {
    if (e == 0) {
        return length;
    }

    static constexpr uint64_t kPow10[10] = {
        1ULL,
        10ULL,
        100ULL,
        1000ULL,
        10000ULL,
        100000ULL,
        1000000ULL,
        10000000ULL,
        100000000ULL,
        1000000000ULL,
    };
    static constexpr uint64_t kTenE19 = 10000000000000000000ULL;

    int32_t exp10 = e;
    while (exp10 >= 19) {
        uint64_t overflow = libcore_rust_bigint_mul_u64(result, length, kTenE19);
        if (overflow != 0) {
            result[length++] = overflow;
        }
        exp10 -= 19;
    }
    while (exp10 >= 9) {
        uint64_t overflow = libcore_rust_bigint_mul_u64(result, length, kPow10[9]);
        if (overflow != 0) {
            result[length++] = overflow;
        }
        exp10 -= 9;
    }
    if (exp10 > 0) {
        uint64_t overflow = libcore_rust_bigint_mul_u64(result, length, kPow10[exp10]);
        if (overflow != 0) {
            result[length++] = overflow;
        }
    }
    return length;
}

uint64_t doubleMantissa(jdouble z) {
    uint64_t m = cbigint_double_to_bits(z);
    return ((m & kExponentMask) != 0ULL) ? ((m & kMantissaMask) | kNormalMask) : (m & kMantissaMask);
}

int32_t doubleExponent(jdouble z) {
    uint64_t bits = cbigint_double_to_bits(z);
    int32_t k = (int32_t)((bits >> 52) & 0x7FFULL);
    return (k != 0) ? (k - kDoubleExpOffset) : (1 - kDoubleExpOffset);
}

uint32_t floatMantissa(jfloat z) {
    uint32_t m = cbigint_float_to_bits(z);
    return ((m & kFloatExponentMask) != 0U) ? ((m & kFloatMantissaMask) | kFloatNormalMask)
                                            : (m & kFloatMantissaMask);
}

int32_t floatExponent(jfloat z) {
    uint32_t bits = cbigint_float_to_bits(z);
    int32_t k = (int32_t)((bits >> 23) & 0xFFU);
    return (k != 0) ? (k - kFloatExpOffset) : (1 - kFloatExpOffset);
}
