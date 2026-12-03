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

/* Portable C23 fallback implementations used on non-ARMv7-NEON hosts (e.g. x86_64 tests). */

#include "libcore_neon.h"
#include "libcore_rust.h"

#include <string.h>

void libcore_neon_swap_shorts(uint16_t* dst, const uint16_t* src, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        uint16_t v;
        memcpy(&v, src + i, sizeof(v));
        v = __builtin_bswap16(v);
        memcpy(dst + i, &v, sizeof(v));
    }
}

void libcore_neon_swap_ints(uint32_t* dst, const uint32_t* src, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        uint32_t v;
        memcpy(&v, src + i, sizeof(v));
        v = __builtin_bswap32(v);
        memcpy(dst + i, &v, sizeof(v));
    }
}

void libcore_neon_swap_longs(uint64_t* dst, const uint64_t* src, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        uint64_t v;
        memcpy(&v, src + i, sizeof(v));
        v = __builtin_bswap64(v);
        memcpy(dst + i, &v, sizeof(v));
    }
}

void libcore_neon_memcpy_aligned(void* dst, const void* src, size_t bytes) {
    if (bytes > 0) {
        memcpy(dst, src, bytes);
    }
}

void libcore_neon_ascii_bytes_to_chars(const uint8_t* src, uint16_t* dst, size_t count) {
    libcore_rust_ascii_bytes_to_chars(src, dst, count);
}

void libcore_neon_latin1_bytes_to_chars(const uint8_t* src, uint16_t* dst, size_t count) {
    libcore_rust_latin1_bytes_to_chars(src, dst, count);
}

void libcore_neon_chars_to_bytes(const uint16_t* src, uint8_t* dst, size_t count, uint16_t max_valid) {
    libcore_rust_chars_to_bytes(src, dst, count, max_valid);
}

uint32_t libcore_neon_adler32(uint32_t adler, const uint8_t* buf, size_t len) {
    return libcore_rust_adler32(adler, buf, len);
}

void libcore_neon_xor_bytes(uint8_t* dst, const uint8_t* src, size_t len) {
    for (size_t i = 0; i < len; ++i) {
        dst[i] ^= src[i];
    }
}
