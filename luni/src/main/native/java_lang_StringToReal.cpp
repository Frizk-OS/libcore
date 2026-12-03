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

#include <cmath>
#include <stdint.h>
#include <cstdlib>
#include <cstring>

#include "JNIHelp.h"
#include "JniConstants.h"
#include "JniException.h"
#include "ScopedUtfChars.h"
#include "cbigint.h"
#include "libcore_cxx23.hpp"

namespace {

constexpr int32_t kMaxDoubleAccuracyWidth = 17;
constexpr int32_t kDefaultDoubleWidth = kMaxDoubleAccuracyWidth;
constexpr uint64_t kDoubleInfiniteLongBits = 0x7FF0000000000000ULL;
constexpr uint64_t kDoubleMinimumLongBits = 0x1ULL;
constexpr uint64_t kDoubleInvalidLongBits = 0xFFFFFFFFFFFFFFFFULL;
constexpr uint64_t kDoubleNormalMask = 0x0010000000000000ULL;

constexpr int32_t kMaxFloatAccuracyWidth = 8;
constexpr int32_t kDefaultFloatWidth = kMaxFloatAccuracyWidth;
constexpr uint32_t kFloatInfiniteIntBits = 0x7F800000U;
constexpr uint32_t kFloatMinimumIntBits = 1U;
constexpr uint32_t kFloatExponentMask = 0x7F800000U;
constexpr uint32_t kFloatNormalMask = 0x00800000U;

constexpr int32_t kDoubleLog5OfTwoToTheN = 23;
constexpr int32_t kFloatLog5OfTwoToTheN = 11;

[[nodiscard]] inline uint64_t doubleToBits(jdouble d) noexcept {
    return libcore::bit_cast_copy<uint64_t>(d);
}

[[nodiscard]] inline jdouble bitsToDouble(uint64_t b) noexcept {
    return libcore::bit_cast_copy<jdouble>(b);
}

[[nodiscard]] inline uint32_t floatToBits(jfloat f) noexcept {
    return libcore::bit_cast_copy<uint32_t>(f);
}

[[nodiscard]] inline jfloat bitsToFloat(uint32_t b) noexcept {
    return libcore::bit_cast_copy<jfloat>(b);
}

inline void addDoubleBits(jdouble& x, int64_t delta) noexcept {
    x = bitsToDouble(static_cast<uint64_t>(static_cast<int64_t>(doubleToBits(x)) + delta));
}

inline void addFloatBits(jfloat& x, int32_t delta) noexcept {
    x = bitsToFloat(static_cast<uint32_t>(static_cast<int32_t>(floatToBits(x)) + delta));
}

[[nodiscard]] constexpr int32_t sizeOfTenToTheE(int32_t e) noexcept {
    return (e / 19) + 1;
}

constexpr jdouble kDoubleTens[] = {
    1.0,    1.0e1,  1.0e2,  1.0e3,  1.0e4,  1.0e5,  1.0e6,  1.0e7,
    1.0e8,  1.0e9,  1.0e10, 1.0e11, 1.0e12, 1.0e13, 1.0e14, 1.0e15,
    1.0e16, 1.0e17, 1.0e18, 1.0e19, 1.0e20, 1.0e21, 1.0e22
};

constexpr uint32_t kFloatTens[] = {
    0x3f800000U, 0x41200000U, 0x42c80000U, 0x447a0000U,
    0x461c4000U, 0x47c35000U, 0x49742400U, 0x4b189680U,
    0x4cbebc20U, 0x4e6e6b28U, 0x501502f9U
};

[[nodiscard]] inline jfloat floatTenToTheE(int32_t e) noexcept {
    return bitsToFloat(kFloatTens[e]);
}

}  // namespace

#define INCREMENT_DOUBLE(_x, _decCount, _incCount) \
    do { \
        addDoubleBits((_x), 1); \
        (_incCount)++; \
        if (((_incCount) > 2) && ((_decCount) > 2)) { \
            if ((_decCount) > (_incCount)) { \
                addDoubleBits((_x), (_decCount) - (_incCount)); \
            } else if ((_incCount) > (_decCount)) { \
                addDoubleBits((_x), -((_incCount) - (_decCount))); \
            } \
            break; \
        } \
    } while (false)

#define DECREMENT_DOUBLE(_x, _decCount, _incCount) \
    do { \
        addDoubleBits((_x), -1); \
        (_decCount)++; \
        if (((_incCount) > 2) && ((_decCount) > 2)) { \
            if ((_decCount) > (_incCount)) { \
                addDoubleBits((_x), (_decCount) - (_incCount)); \
            } else if ((_incCount) > (_decCount)) { \
                addDoubleBits((_x), -((_incCount) - (_decCount))); \
            } \
            break; \
        } \
    } while (false)

#define INCREMENT_FLOAT(_x, _decCount, _incCount) \
    do { \
        addFloatBits((_x), 1); \
        (_incCount)++; \
        if (((_incCount) > 2) && ((_decCount) > 2)) { \
            if ((_decCount) > (_incCount)) { \
                addFloatBits((_x), (_decCount) - (_incCount)); \
            } else if ((_incCount) > (_decCount)) { \
                addFloatBits((_x), -((_incCount) - (_decCount))); \
            } \
            break; \
        } \
    } while (false)

#define DECREMENT_FLOAT(_x, _decCount, _incCount) \
    do { \
        addFloatBits((_x), -1); \
        (_decCount)++; \
        if (((_incCount) > 2) && ((_decCount) > 2)) { \
            if ((_decCount) > (_incCount)) { \
                addFloatBits((_x), (_decCount) - (_incCount)); \
            } else if ((_incCount) > (_decCount)) { \
                addFloatBits((_x), -((_incCount) - (_decCount))); \
            } \
            break; \
        } \
    } while (false)

#define allocateU64(x, n) \
    if (!((x) = reinterpret_cast<uint64_t*>(std::malloc(static_cast<size_t>(n) * sizeof(uint64_t))))) goto OutOfMemory

static jdouble createDouble1(JNIEnv* env, uint64_t* f, int32_t length, jint e);
static jdouble doubleAlgorithm(JNIEnv* env, uint64_t* f, int32_t length, jint e, jdouble z);
static jfloat createFloat1(JNIEnv* env, uint64_t* f, int32_t length, jint e);
static jfloat floatAlgorithm(JNIEnv* env, uint64_t* f, int32_t length, jint e, jfloat z);

static jdouble createDouble(JNIEnv* env, const char* s, jint e) {
    uint64_t def[kDefaultDoubleWidth];
    uint64_t defBackup[kDefaultDoubleWidth];
    uint64_t* f = def;
    uint64_t* fNoOverflow = defBackup;
    uint64_t* tempBackup = nullptr;
    uint32_t overflow = 0;
    jdouble result = 0.0;
    int32_t index = 1;

    *f = 0;
    do {
        if (*s >= '0' && *s <= '9') {
            std::memcpy(fNoOverflow, f, sizeof(uint64_t) * static_cast<size_t>(index));
            overflow = simpleAppendDecimalDigitHighPrecision(f, index, static_cast<uint64_t>(*s - '0'));
            if (overflow != 0) {
                f[index++] = overflow;
                if (index >= kMaxDoubleAccuracyWidth) {
                    index--;
                    std::memcpy(f, fNoOverflow, sizeof(uint64_t) * static_cast<size_t>(index));
                    break;
                }
                if (tempBackup != nullptr) {
                    fNoOverflow = tempBackup;
                }
            }
        } else {
            index = -1;
        }
    } while (index > 0 && *(++s) != '\0');

    const int unprocessedDigits = static_cast<int>(std::strlen(s));
    if (unprocessedDigits > 0) {
        e += unprocessedDigits;
        if (index > -1) {
            if (e == 0) {
                result = toDoubleHighPrecision(f, index);
            } else if (e < 0) {
                result = createDouble1(env, f, index, e);
            } else {
                result = bitsToDouble(kDoubleInfiniteLongBits);
            }
        } else {
            result = bitsToDouble(kDoubleInvalidLongBits);
        }
    } else {
        if (index > -1) {
            if (e == 0) {
                result = toDoubleHighPrecision(f, index);
            } else {
                result = createDouble1(env, f, index, e);
            }
        } else {
            result = bitsToDouble(kDoubleInvalidLongBits);
        }
    }

    return result;
}

static jdouble createDouble1(JNIEnv* env, uint64_t* f, int32_t length, jint e) {
    static constexpr jint APPROX_MIN_MAGNITUDE = -309;
    static constexpr jint APPROX_MAX_MAGNITUDE = 309;

    jdouble result = 0.0;
    int32_t numBits = highestSetBitHighPrecision(f, length) + 1;
    numBits -= lowestSetBitHighPrecision(f, length);
    if (numBits < 54 && e >= 0 && e < kDoubleLog5OfTwoToTheN) {
        return toDoubleHighPrecision(f, length) * kDoubleTens[e];
    }
    if (numBits < 54 && e < 0 && (-e) < kDoubleLog5OfTwoToTheN) {
        return toDoubleHighPrecision(f, length) / kDoubleTens[-e];
    }
    if (e >= 0 && e < APPROX_MAX_MAGNITUDE) {
        result = toDoubleHighPrecision(f, length) * std::pow(10.0, e);
    } else if (e >= APPROX_MAX_MAGNITUDE) {
        result = toDoubleHighPrecision(f, length);
        if (result == 0.0) {
            result = bitsToDouble(kDoubleMinimumLongBits);
        } else {
            return bitsToDouble(kDoubleInfiniteLongBits);
        }
    } else if (e > APPROX_MIN_MAGNITUDE) {
        result = toDoubleHighPrecision(f, length) / std::pow(10.0, -e);
    }

    if (e <= APPROX_MIN_MAGNITUDE) {
        result = toDoubleHighPrecision(f, length) * std::pow(10.0, e + 52);
        result = result * std::pow(10.0, -52);
    }

    if (result == 0.0) {
        result = bitsToDouble(kDoubleMinimumLongBits);
    }

    return doubleAlgorithm(env, f, length, e, result);
}

static jdouble doubleAlgorithm(JNIEnv* env, uint64_t* f, int32_t length, jint e, jdouble z) {
    uint64_t* x = nullptr;
    uint64_t* y = nullptr;
    uint64_t* D = nullptr;
    uint64_t* D2 = nullptr;
    int32_t xLength = 0;
    int32_t yLength = 0;
    int32_t DLength = 0;
    int32_t D2Length = 0;
    int32_t decApproxCount = 0;
    int32_t incApproxCount = 0;

    do {
        uint64_t m = doubleMantissa(z);
        int32_t k = doubleExponent(z);

        if (x != nullptr && x != f) {
            std::free(x);
        }
        std::free(y);
        std::free(D);
        std::free(D2);
        x = y = D = D2 = nullptr;

        if (e >= 0 && k >= 0) {
            xLength = sizeOfTenToTheE(e) + length;
            allocateU64(x, xLength);
            std::memset(x + length, 0, sizeof(uint64_t) * static_cast<size_t>(xLength - length));
            std::memcpy(x, f, sizeof(uint64_t) * static_cast<size_t>(length));
            timesTenToTheEHighPrecision(x, xLength, e);

            yLength = (k >> 6) + 2;
            allocateU64(y, yLength);
            std::memset(y + 1, 0, sizeof(uint64_t) * static_cast<size_t>(yLength - 1));
            *y = m;
            simpleShiftLeftHighPrecision(y, yLength, k);
        } else if (e >= 0) {
            xLength = sizeOfTenToTheE(e) + length + ((-k) >> 6) + 1;
            allocateU64(x, xLength);
            std::memset(x + length, 0, sizeof(uint64_t) * static_cast<size_t>(xLength - length));
            std::memcpy(x, f, sizeof(uint64_t) * static_cast<size_t>(length));
            timesTenToTheEHighPrecision(x, xLength, e);
            simpleShiftLeftHighPrecision(x, xLength, -k);

            yLength = 1;
            allocateU64(y, 1);
            *y = m;
        } else if (k >= 0) {
            xLength = length;
            x = f;

            yLength = sizeOfTenToTheE(-e) + 2 + (k >> 6);
            allocateU64(y, yLength);
            std::memset(y + 1, 0, sizeof(uint64_t) * static_cast<size_t>(yLength - 1));
            *y = m;
            timesTenToTheEHighPrecision(y, yLength, -e);
            simpleShiftLeftHighPrecision(y, yLength, k);
        } else {
            xLength = length + ((-k) >> 6) + 1;
            allocateU64(x, xLength);
            std::memset(x + length, 0, sizeof(uint64_t) * static_cast<size_t>(xLength - length));
            std::memcpy(x, f, sizeof(uint64_t) * static_cast<size_t>(length));
            simpleShiftLeftHighPrecision(x, xLength, -k);

            yLength = sizeOfTenToTheE(-e) + 1;
            allocateU64(y, yLength);
            std::memset(y + 1, 0, sizeof(uint64_t) * static_cast<size_t>(yLength - 1));
            *y = m;
            timesTenToTheEHighPrecision(y, yLength, -e);
        }

        const int32_t comparison = compareHighPrecision(x, xLength, y, yLength);
        if (comparison > 0) {
            DLength = xLength;
            allocateU64(D, DLength);
            std::memcpy(D, x, static_cast<size_t>(DLength) * sizeof(uint64_t));
            subtractHighPrecision(D, DLength, y, yLength);
        } else if (comparison != 0) {
            DLength = yLength;
            allocateU64(D, DLength);
            std::memcpy(D, y, static_cast<size_t>(DLength) * sizeof(uint64_t));
            subtractHighPrecision(D, DLength, x, xLength);
        } else {
            DLength = 1;
            allocateU64(D, 1);
            *D = 0;
        }

        D2Length = DLength + 1;
        allocateU64(D2, D2Length);
        m <<= 1;
        multiplyHighPrecision(D, DLength, &m, 1, D2, D2Length);
        m >>= 1;

        const int32_t comparison2 = compareHighPrecision(D2, D2Length, y, yLength);
        if (comparison2 < 0) {
            if (comparison < 0 && m == kDoubleNormalMask) {
                simpleShiftLeftHighPrecision(D2, D2Length, 1);
                if (compareHighPrecision(D2, D2Length, y, yLength) > 0) {
                    DECREMENT_DOUBLE(z, decApproxCount, incApproxCount);
                } else {
                    break;
                }
            } else {
                break;
            }
        } else if (comparison2 == 0) {
            if ((m & 1ULL) == 0ULL) {
                if (comparison < 0 && m == kDoubleNormalMask) {
                    DECREMENT_DOUBLE(z, decApproxCount, incApproxCount);
                } else {
                    break;
                }
            } else if (comparison < 0) {
                DECREMENT_DOUBLE(z, decApproxCount, incApproxCount);
                break;
            } else {
                INCREMENT_DOUBLE(z, decApproxCount, incApproxCount);
                break;
            }
        } else if (comparison < 0) {
            DECREMENT_DOUBLE(z, decApproxCount, incApproxCount);
        } else {
            if (doubleToBits(z) == kDoubleInfiniteLongBits) {
                break;
            }
            INCREMENT_DOUBLE(z, decApproxCount, incApproxCount);
        }
    } while (true);

    if (x != nullptr && x != f) {
        std::free(x);
    }
    std::free(y);
    std::free(D);
    std::free(D2);
    return z;

OutOfMemory:
    if (x != nullptr && x != f) {
        std::free(x);
    }
    std::free(y);
    std::free(D);
    std::free(D2);
    jniThrowOutOfMemoryError(env, nullptr);
    return z;
}

static jfloat createFloat(JNIEnv* env, const char* s, jint e) {
    uint64_t def[kDefaultFloatWidth];
    uint64_t defBackup[kDefaultFloatWidth];
    uint64_t* f = def;
    uint64_t* fNoOverflow = defBackup;
    uint64_t* tempBackup = nullptr;
    uint32_t overflow = 0;
    jfloat result = 0.0f;
    int32_t index = 1;

    *f = 0;
    do {
        if (*s >= '0' && *s <= '9') {
            std::memcpy(fNoOverflow, f, sizeof(uint64_t) * static_cast<size_t>(index));
            overflow = simpleAppendDecimalDigitHighPrecision(f, index, static_cast<uint64_t>(*s - '0'));
            if (overflow != 0) {
                f[index++] = overflow;
                if (index >= kMaxFloatAccuracyWidth) {
                    index--;
                    std::memcpy(f, fNoOverflow, sizeof(uint64_t) * static_cast<size_t>(index));
                    break;
                }
                if (tempBackup != nullptr) {
                    fNoOverflow = tempBackup;
                }
            }
        } else {
            index = -1;
        }
    } while (index > 0 && *(++s) != '\0');

    const int unprocessedDigits = static_cast<int>(std::strlen(s));
    if (unprocessedDigits > 0) {
        e += unprocessedDigits;
        if (index > -1) {
            if (e <= 0) {
                result = createFloat1(env, f, index, e);
            } else {
                result = bitsToFloat(kFloatInfiniteIntBits);
            }
        } else {
            result = bitsToFloat(static_cast<uint32_t>(index));
        }
    } else {
        if (index > -1) {
            result = createFloat1(env, f, index, e);
        } else {
            result = bitsToFloat(static_cast<uint32_t>(index));
        }
    }

    return result;
}

static jfloat createFloat1(JNIEnv* env, uint64_t* f, int32_t length, jint e) {
    jfloat result = 0.0f;
    const int32_t numBits = highestSetBitHighPrecision(f, length) + 1;
    if (numBits < 25 && e >= 0 && e < kFloatLog5OfTwoToTheN) {
        return static_cast<jfloat>(static_cast<int32_t>(f[0])) * floatTenToTheE(e);
    }
    if (numBits < 25 && e < 0 && (-e) < kFloatLog5OfTwoToTheN) {
        return static_cast<jfloat>(static_cast<int32_t>(f[0])) / floatTenToTheE(-e);
    }
    if (e >= 0 && e < 39) {
        result = static_cast<jfloat>(toDoubleHighPrecision(f, length) * std::pow(10.0, static_cast<double>(e)));
    } else if (e >= 39) {
        result = static_cast<jfloat>(toDoubleHighPrecision(f, length));
        if (result == 0.0f) {
            result = bitsToFloat(kFloatMinimumIntBits);
        } else {
            result = bitsToFloat(kFloatInfiniteIntBits);
        }
    } else if (e > -309) {
        jdouble dresult = toDoubleHighPrecision(f, length) / std::pow(10.0, static_cast<double>(-e));
        if (IS_DENORMAL_DBL(dresult)) {
            return bitsToFloat(0);
        }
        int dexp = doubleExponent(dresult) + 51;
        uint64_t dmant = doubleMantissa(dresult);
        if (dexp <= -155) {
            return bitsToFloat(0);
        }
        if ((dexp <= -127) && (dexp > -155)) {
            uint32_t fmant = static_cast<uint32_t>(dmant >> 29);
            uint32_t fovfl = static_cast<uint32_t>(dmant & 0x1FFFFFFFULL) << 3;
            while ((dexp < -127) && ((fmant | fovfl) != 0)) {
                if ((fmant & 1U) != 0U) {
                    fovfl |= 0x80000000U;
                }
                fovfl >>= 1;
                fmant >>= 1;
                dexp++;
            }
            if ((fovfl & 0x80000000U) != 0U) {
                if ((fovfl & 0x7FFFFFFCU) != 0U || (fmant & 1U) != 0U) {
                    fmant++;
                }
            } else if ((fovfl & 0x40000000U) != 0U) {
                if ((fovfl & 0x3FFFFFFCU) != 0U) {
                    fmant++;
                }
            }
            result = bitsToFloat(fmant);
        } else {
            result = static_cast<jfloat>(dresult);
        }
    }

    if (e <= -309 || floatToBits(result) == 0U) {
        result = bitsToFloat(kFloatMinimumIntBits);
    }

    return floatAlgorithm(env, f, length, e, result);
}

static jfloat floatAlgorithm(JNIEnv* env, uint64_t* f, int32_t length, jint e, jfloat z) {
    uint64_t* x = nullptr;
    uint64_t* y = nullptr;
    uint64_t* D = nullptr;
    uint64_t* D2 = nullptr;
    int32_t xLength = 0;
    int32_t yLength = 0;
    int32_t DLength = 0;
    int32_t D2Length = 0;
    int32_t decApproxCount = 0;
    int32_t incApproxCount = 0;

    do {
        uint64_t m = floatMantissa(z);
        int32_t k = floatExponent(z);

        if (x != nullptr && x != f) {
            std::free(x);
        }
        std::free(y);
        std::free(D);
        std::free(D2);
        x = y = D = D2 = nullptr;

        if (e >= 0 && k >= 0) {
            xLength = sizeOfTenToTheE(e) + length;
            allocateU64(x, xLength);
            std::memset(x + length, 0, sizeof(uint64_t) * static_cast<size_t>(xLength - length));
            std::memcpy(x, f, sizeof(uint64_t) * static_cast<size_t>(length));
            timesTenToTheEHighPrecision(x, xLength, e);

            yLength = (k >> 6) + 2;
            allocateU64(y, yLength);
            std::memset(y + 1, 0, sizeof(uint64_t) * static_cast<size_t>(yLength - 1));
            *y = m;
            simpleShiftLeftHighPrecision(y, yLength, k);
        } else if (e >= 0) {
            xLength = sizeOfTenToTheE(e) + length + ((-k) >> 6) + 1;
            allocateU64(x, xLength);
            std::memset(x + length, 0, sizeof(uint64_t) * static_cast<size_t>(xLength - length));
            std::memcpy(x, f, sizeof(uint64_t) * static_cast<size_t>(length));
            timesTenToTheEHighPrecision(x, xLength, e);
            simpleShiftLeftHighPrecision(x, xLength, -k);

            yLength = 1;
            allocateU64(y, 1);
            *y = m;
        } else if (k >= 0) {
            xLength = length;
            x = f;

            yLength = sizeOfTenToTheE(-e) + 2 + (k >> 6);
            allocateU64(y, yLength);
            std::memset(y + 1, 0, sizeof(uint64_t) * static_cast<size_t>(yLength - 1));
            *y = m;
            timesTenToTheEHighPrecision(y, yLength, -e);
            simpleShiftLeftHighPrecision(y, yLength, k);
        } else {
            xLength = length + ((-k) >> 6) + 1;
            allocateU64(x, xLength);
            std::memset(x + length, 0, sizeof(uint64_t) * static_cast<size_t>(xLength - length));
            std::memcpy(x, f, sizeof(uint64_t) * static_cast<size_t>(length));
            simpleShiftLeftHighPrecision(x, xLength, -k);

            yLength = sizeOfTenToTheE(-e) + 1;
            allocateU64(y, yLength);
            std::memset(y + 1, 0, sizeof(uint64_t) * static_cast<size_t>(yLength - 1));
            *y = m;
            timesTenToTheEHighPrecision(y, yLength, -e);
        }

        const int32_t comparison = compareHighPrecision(x, xLength, y, yLength);
        if (comparison > 0) {
            DLength = xLength;
            allocateU64(D, DLength);
            std::memcpy(D, x, static_cast<size_t>(DLength) * sizeof(uint64_t));
            subtractHighPrecision(D, DLength, y, yLength);
        } else if (comparison != 0) {
            DLength = yLength;
            allocateU64(D, DLength);
            std::memcpy(D, y, static_cast<size_t>(DLength) * sizeof(uint64_t));
            subtractHighPrecision(D, DLength, x, xLength);
        } else {
            DLength = 1;
            allocateU64(D, 1);
            *D = 0;
        }

        D2Length = DLength + 1;
        allocateU64(D2, D2Length);
        m <<= 1;
        multiplyHighPrecision(D, DLength, &m, 1, D2, D2Length);
        m >>= 1;

        const int32_t comparison2 = compareHighPrecision(D2, D2Length, y, yLength);
        if (comparison2 < 0) {
            if (comparison < 0 && m == kFloatNormalMask) {
                simpleShiftLeftHighPrecision(D2, D2Length, 1);
                if (compareHighPrecision(D2, D2Length, y, yLength) > 0) {
                    DECREMENT_FLOAT(z, decApproxCount, incApproxCount);
                } else {
                    break;
                }
            } else {
                break;
            }
        } else if (comparison2 == 0) {
            if ((m & 1ULL) == 0ULL) {
                if (comparison < 0 && m == kFloatNormalMask) {
                    DECREMENT_FLOAT(z, decApproxCount, incApproxCount);
                } else {
                    break;
                }
            } else if (comparison < 0) {
                DECREMENT_FLOAT(z, decApproxCount, incApproxCount);
                break;
            } else {
                INCREMENT_FLOAT(z, decApproxCount, incApproxCount);
                break;
            }
        } else if (comparison < 0) {
            DECREMENT_FLOAT(z, decApproxCount, incApproxCount);
        } else {
            if (floatToBits(z) == kFloatExponentMask) {
                break;
            }
            INCREMENT_FLOAT(z, decApproxCount, incApproxCount);
        }
    } while (true);

    if (x != nullptr && x != f) {
        std::free(x);
    }
    std::free(y);
    std::free(D);
    std::free(D2);
    return z;

OutOfMemory:
    if (x != nullptr && x != f) {
        std::free(x);
    }
    std::free(y);
    std::free(D);
    std::free(D2);
    jniThrowOutOfMemoryError(env, nullptr);
    return z;
}

static jfloat StringToReal_parseFltImpl(JNIEnv* env, jclass, jstring s, jint e) {
    ScopedUtfChars str(env, s);
    if (str.c_str() == nullptr) {
        return 0.0f;
    }
    return createFloat(env, str.c_str(), e);
}

static jdouble StringToReal_parseDblImpl(JNIEnv* env, jclass, jstring s, jint e) {
    ScopedUtfChars str(env, s);
    if (str.c_str() == nullptr) {
        return 0.0;
    }
    return createDouble(env, str.c_str(), e);
}

static JNINativeMethod gMethods[] = {
    NATIVE_METHOD(StringToReal, parseFltImpl, "(Ljava/lang/String;I)F"),
    NATIVE_METHOD(StringToReal, parseDblImpl, "(Ljava/lang/String;I)D"),
};

void register_java_lang_StringToReal(JNIEnv* env) {
    jniRegisterNativeMethods(env, "java/lang/StringToReal", gMethods, NELEM(gMethods));
}
