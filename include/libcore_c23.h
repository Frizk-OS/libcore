/*
 * Copyright (C) 2026 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef LIBCORE_C23_H_INCLUDED
#define LIBCORE_C23_H_INCLUDED

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef LIBCORE_NELEM
#define LIBCORE_NELEM(x) ((int)(sizeof(x) / sizeof((x)[0])))
#endif

#ifndef LIBCORE_NATIVE_METHOD
#define LIBCORE_NATIVE_METHOD(className, functionName, signature) \
    { #functionName, signature, (void*)(className ## _ ## functionName) }
#endif

#define libcore_bswap16(x) __builtin_bswap16((uint16_t)(x))
#define libcore_bswap32(x) __builtin_bswap32((uint32_t)(x))
#define libcore_bswap64(x) __builtin_bswap64((uint64_t)(x))

static inline uint32_t libcore_float_to_bits(float f) {
    uint32_t bits = 0;
    memcpy(&bits, &f, sizeof(bits));
    return bits;
}

static inline float libcore_bits_to_float(uint32_t bits) {
    float f = 0.0f;
    memcpy(&f, &bits, sizeof(f));
    return f;
}

static inline uint64_t libcore_double_to_bits(double d) {
    uint64_t bits = 0;
    memcpy(&bits, &d, sizeof(bits));
    return bits;
}

static inline double libcore_bits_to_double(uint64_t bits) {
    double d = 0.0;
    memcpy(&d, &bits, sizeof(d));
    return d;
}

#endif /* LIBCORE_C23_H_INCLUDED */
