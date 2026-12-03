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

#ifndef CBIGINT_H_INCLUDED
#define CBIGINT_H_INCLUDED

#include "jni.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

static inline uint64_t cbigint_double_to_bits(jdouble dbl) {
    uint64_t bits = 0;
    memcpy(&bits, &dbl, sizeof(bits));
    return bits;
}

static inline jdouble cbigint_bits_to_double(uint64_t bits) {
    jdouble dbl = 0.0;
    memcpy(&dbl, &bits, sizeof(dbl));
    return dbl;
}

static inline uint32_t cbigint_float_to_bits(jfloat flt) {
    uint32_t bits = 0;
    memcpy(&bits, &flt, sizeof(bits));
    return bits;
}

static inline bool cbigint_is_denormal_double(jdouble dbl) {
    uint64_t bits = cbigint_double_to_bits(dbl);
    return ((bits & 0x7FF0000000000000ULL) == 0ULL) &&
           ((bits & 0x000FFFFFFFFFFFFFULL) != 0ULL);
}

#define IS_DENORMAL_DBL(dbl) cbigint_is_denormal_double((dbl))

void multiplyHighPrecision(uint64_t* arg1, int32_t length1, uint64_t* arg2, int32_t length2,
        uint64_t* result, int32_t length);
uint32_t simpleAppendDecimalDigitHighPrecision(uint64_t* arg1, int32_t length, uint64_t digit);
jdouble toDoubleHighPrecision(uint64_t* arg, int32_t length);
uint64_t doubleMantissa(jdouble z);
int32_t compareHighPrecision(uint64_t* arg1, int32_t length1, uint64_t* arg2, int32_t length2);
int32_t highestSetBitHighPrecision(uint64_t* arg, int32_t length);
void subtractHighPrecision(uint64_t* arg1, int32_t length1, uint64_t* arg2, int32_t length2);
int32_t doubleExponent(jdouble z);
int32_t addHighPrecision(uint64_t* arg1, int32_t length1, uint64_t* arg2, int32_t length2);
int32_t lowestSetBit(uint64_t* y);
int32_t timesTenToTheEHighPrecision(uint64_t* result, int32_t length, jint e);
int32_t highestSetBit(uint64_t* y);
int32_t lowestSetBitHighPrecision(uint64_t* arg, int32_t length);
void simpleShiftLeftHighPrecision(uint64_t* arg1, int32_t length, int32_t arg2);
uint32_t floatMantissa(jfloat z);
int32_t simpleAddHighPrecision(uint64_t* arg1, int32_t length, uint64_t arg2);
int32_t floatExponent(jfloat z);

#ifdef __cplusplus
}
#endif

#endif /* CBIGINT_H_INCLUDED */
