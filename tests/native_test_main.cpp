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

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cbigint.h"
#include "libcore_c23.h"
#include "libcore_cxx23.hpp"
#include "libcore_neon.h"
#include "libcore_rust.h"

namespace {

int g_failures = 0;

void check_impl(bool cond, const char* expr, int line) {
    if (!cond) {
        fprintf(stderr, "FAIL line %d: %s\n", line, expr);
        ++g_failures;
    }
}

#define CHECK(expr) check_impl(static_cast<bool>(expr), #expr, __LINE__)

void test_cxx23_and_c23_helpers() {
    CHECK(libcore::bswap16(0x1234U) == 0x3412U);
    CHECK(libcore::bswap32(0x12345678U) == 0x78563412U);
    CHECK(libcore::bswap64(0x0102030405060708ULL) == 0x0807060504030201ULL);

    CHECK(libcore_bswap16(0xABCDU) == 0xCDABU);
    CHECK(libcore_bswap32(0xAABBCCDDU) == 0xDDCCBBAAU);

    const float f = -12.5f;
    const uint32_t f_bits = libcore::bit_cast_copy<uint32_t>(f);
    CHECK(f_bits == libcore_float_to_bits(f));
    CHECK(libcore_bits_to_float(f_bits) == f);

    const double d = 3.141592653589793;
    const uint64_t d_bits = libcore::bit_cast_copy<uint64_t>(d);
    CHECK(d_bits == libcore_double_to_bits(d));
    CHECK(libcore_bits_to_double(d_bits) == d);

    int cleaned = 0;
    {
        auto guard = libcore::make_scope_exit([&]() { ++cleaned; });
        (void)guard;
    }
    CHECK(cleaned == 1);

    {
        auto released_guard = libcore::make_scope_exit([&]() { ++cleaned; });
        released_guard.release();
    }
    CHECK(cleaned == 1);
}

void test_neon_memory_and_xor() {
    uint16_t s_in[11];
    uint16_t s_out[11]{};
    for (size_t i = 0; i < 11; ++i) {
        s_in[i] = static_cast<uint16_t>(0x1000U + i * 0x0101U);
    }
    libcore_neon_swap_shorts(s_out, s_in, 11);
    for (size_t i = 0; i < 11; ++i) {
        CHECK(s_out[i] == libcore::bswap16(s_in[i]));
    }

    uint32_t i_in[9];
    uint32_t i_out[9]{};
    for (size_t i = 0; i < 9; ++i) {
        i_in[i] = static_cast<uint32_t>(0x11223344U + i * 0x01020304U);
    }
    libcore_neon_swap_ints(i_out, i_in, 9);
    for (size_t i = 0; i < 9; ++i) {
        CHECK(i_out[i] == libcore::bswap32(i_in[i]));
    }

    uint64_t l_in[5];
    uint64_t l_out[5]{};
    for (size_t i = 0; i < 5; ++i) {
        l_in[i] = 0x0102030405060708ULL + i * 0x0101010101010101ULL;
    }
    libcore_neon_swap_longs(l_out, l_in, 5);
    for (size_t i = 0; i < 5; ++i) {
        CHECK(l_out[i] == libcore::bswap64(l_in[i]));
    }

    uint8_t src[137];
    uint8_t dst[137]{};
    for (size_t i = 0; i < sizeof(src); ++i) {
        src[i] = static_cast<uint8_t>((i * 37U + 13U) & 0xFFU);
    }
    libcore_neon_memcpy_aligned(dst, src, sizeof(src));
    CHECK(memcmp(dst, src, sizeof(src)) == 0);

    uint8_t mask[137];
    for (size_t i = 0; i < sizeof(mask); ++i) {
        mask[i] = 0xA5U;
    }
    libcore_neon_xor_bytes(dst, mask, sizeof(dst));
    libcore_neon_xor_bytes(dst, mask, sizeof(dst));
    CHECK(memcmp(dst, src, sizeof(src)) == 0);
}

void test_charsets_and_utf8() {
    uint8_t bytes[35];
    uint16_t chars[35]{};
    for (size_t i = 0; i < sizeof(bytes); ++i) {
        bytes[i] = static_cast<uint8_t>(i & 1 ? (0x80U + i) : ('A' + (i % 26)));
    }

    libcore_neon_ascii_bytes_to_chars(bytes, chars, sizeof(bytes));
    for (size_t i = 0; i < sizeof(bytes); ++i) {
        const uint16_t expected = (bytes[i] & 0x80U) ? 0xFFFD : bytes[i];
        CHECK(chars[i] == expected);
    }

    libcore_neon_latin1_bytes_to_chars(bytes, chars, sizeof(bytes));
    for (size_t i = 0; i < sizeof(bytes); ++i) {
        CHECK(chars[i] == static_cast<uint16_t>(bytes[i]));
    }

    uint8_t back[35]{};
    libcore_neon_chars_to_bytes(chars, back, sizeof(bytes), 0x7F);
    for (size_t i = 0; i < sizeof(bytes); ++i) {
        const uint8_t expected = (bytes[i] <= 0x7F) ? bytes[i] : '?';
        CHECK(back[i] == expected);
    }

    // UTF-16 -> UTF-8: 'A', U+00E9, U+1F600 (D83D DE00), lone high surrogate D800 -> '?'
    const uint16_t utf16[] = { 'A', 0x00E9, 0xD83D, 0xDE00, 0xD800 };
    const size_t expected_len = libcore_rust_utf16_utf8_len(utf16, 5);
    CHECK(expected_len == 1 + 2 + 4 + 1);

    uint8_t utf8[16]{};
    size_t out_len = 0;
    const int32_t rc = libcore_rust_utf16_to_utf8(utf16, 5, utf8, sizeof(utf8), &out_len);
    CHECK(rc == 0);
    CHECK(out_len == 8);
    const uint8_t expected_utf8[] = { 'A', 0xC3, 0xA9, 0xF0, 0x9F, 0x98, 0x80, '?' };
    CHECK(memcmp(utf8, expected_utf8, sizeof(expected_utf8)) == 0);
}

void test_checksums() {
    const uint8_t* data = reinterpret_cast<const uint8_t*>("123456789");
    CHECK(libcore_neon_adler32(1U, data, 9) == 0x091E01DEU);
    CHECK(libcore_rust_crc32(0U, data, 9) == 0xCBF43926U);

    // Split across chunks + longer buffer to exercise SIMD/slice-by-8 path.
    uint8_t big[257];
    for (size_t i = 0; i < sizeof(big); ++i) {
        big[i] = static_cast<uint8_t>((i * 7U + 3U) & 0xFFU);
    }
    const uint32_t adler_full = libcore_neon_adler32(1U, big, sizeof(big));
    uint32_t adler_split = libcore_neon_adler32(1U, big, 73);
    adler_split = libcore_neon_adler32(adler_split, big + 73, sizeof(big) - 73);
    CHECK(adler_full == adler_split);

    const uint32_t crc_full = libcore_rust_crc32(0U, big, sizeof(big));
    uint32_t crc_split = libcore_rust_crc32(0U, big, 73);
    crc_split = libcore_rust_crc32(crc_split, big + 73, sizeof(big) - 73);
    CHECK(crc_full == crc_split);
}

void test_cbigint() {
    uint64_t a[2] = { 0xFFFFFFFFFFFFFFFFULL, 0ULL };
    const uint32_t carry = simpleAddHighPrecision(a, 2, 1ULL);
    CHECK(carry == 0U);
    CHECK(a[0] == 0ULL);
    CHECK(a[1] == 1ULL);

    uint64_t m1[2] = { 0x100000000ULL, 0ULL };
    uint64_t m2[1] = { 0x100000000ULL };
    uint64_t res[3] = { 0, 0, 0 };
    multiplyHighPrecision(m1, 2, m2, 1, res, 3);
    CHECK(res[0] == 0ULL);
    CHECK(res[1] == 1ULL);
    CHECK(res[2] == 0ULL);

    uint64_t ten3[2] = { 1ULL, 0ULL };
    const int32_t len = timesTenToTheEHighPrecision(ten3, 1, 3);
    CHECK(len == 1);
    CHECK(ten3[0] == 1000ULL);
    CHECK(simpleAppendDecimalDigitHighPrecision(ten3, 2, 7ULL) == 0U);
    CHECK(ten3[0] == 10007ULL);

    // Highest/lowest set bits are 1-based in cbigint semantics (10007 = 0x2717 -> bit 14 & bit 1)
    CHECK(highestSetBitHighPrecision(ten3, 2) == 14);
    CHECK(lowestSetBitHighPrecision(ten3, 2) == 1);

    uint64_t one_lim[1] = { 10ULL };
    simpleShiftLeftHighPrecision(one_lim, 1, 4);
    CHECK(one_lim[0] == 160ULL);
}

void test_rust_utils() {
    const char* raw_path = "/usr/local/../bin//./clang/";
    uint8_t out_path[128]{};
    size_t out_len = 0;
    CHECK(libcore_rust_canonicalize_lexical(
        reinterpret_cast<const uint8_t*>(raw_path), strlen(raw_path),
        out_path, sizeof(out_path), &out_len) == 0);
    CHECK(out_len == 14);
    CHECK(memcmp(out_path, "/usr/bin/clang", 14) == 0);

    uint8_t secret[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    const uint8_t same[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    const uint8_t diff[8] = { 1, 2, 3, 4, 5, 6, 7, 9 };
    CHECK(libcore_rust_ct_memcmp(secret, same, 8) == 0);
    CHECK(libcore_rust_ct_memcmp(secret, diff, 8) != 0);

    uint8_t hex[16]{};
    CHECK(libcore_rust_hex_encode(secret, 4, hex, sizeof(hex)) == 0);
    CHECK(memcmp(hex, "01020304", 8) == 0);

    libcore_rust_secure_zero(secret, sizeof(secret));
    for (uint8_t b : secret) {
        CHECK(b == 0);
    }

    bool is_hex = false;
    CHECK(libcore_rust_validate_float_str(
        reinterpret_cast<const uint8_t*>("-1.25e+10"), 9, &is_hex) == 0);
    CHECK(!is_hex);
    CHECK(libcore_rust_validate_float_str(
        reinterpret_cast<const uint8_t*>("0x1.fp2"), 7, &is_hex) == 0);
    CHECK(is_hex);
    CHECK(libcore_rust_validate_float_str(
        reinterpret_cast<const uint8_t*>("bad_num"), 7, &is_hex) == -1);
}

}  // namespace

int main() {
    test_cxx23_and_c23_helpers();
    test_neon_memory_and_xor();
    test_charsets_and_utf8();
    test_checksums();
    test_cbigint();
    test_rust_utils();

    if (g_failures != 0) {
        fprintf(stderr, "libcore native tests FAILED: %d failure(s)\n", g_failures);
        return 1;
    }
    printf("libcore native tests PASSED\n");
    return 0;
}
