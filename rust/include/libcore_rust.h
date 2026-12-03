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

#ifndef LIBCORE_RUST_H_INCLUDED
#define LIBCORE_RUST_H_INCLUDED

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Charset fast-paths & UTF-16 <-> UTF-8 (Java Charsets semantics) */
size_t libcore_rust_utf16_utf8_len(const uint16_t* src, size_t src_len);
int32_t libcore_rust_utf16_to_utf8(const uint16_t* src, size_t src_len,
                                   uint8_t* dst, size_t dst_cap,
                                   size_t* out_len);
void libcore_rust_ascii_bytes_to_chars(const uint8_t* src, uint16_t* dst, size_t len);
void libcore_rust_latin1_bytes_to_chars(const uint8_t* src, uint16_t* dst, size_t len);
void libcore_rust_chars_to_bytes(const uint16_t* src, uint8_t* dst, size_t len, uint16_t max_valid);

/* Checksums (zlib-compatible Adler-32 and slice-by-8 CRC-32) */
uint32_t libcore_rust_adler32(uint32_t adler, const uint8_t* buf, size_t len);
uint32_t libcore_rust_crc32(uint32_t crc, const uint8_t* buf, size_t len);

/* High-precision multi-limb integer arithmetic (cbigint backend) */
int32_t libcore_rust_bigint_compare(const uint64_t* a, int32_t len_a,
                                    const uint64_t* b, int32_t len_b);
int32_t libcore_rust_bigint_add(uint64_t* a, int32_t len_a,
                                const uint64_t* b, int32_t len_b);
int32_t libcore_rust_bigint_simple_add(uint64_t* a, int32_t len_a, uint64_t val);
void libcore_rust_bigint_sub(uint64_t* a, int32_t len_a,
                             const uint64_t* b, int32_t len_b);
uint64_t libcore_rust_bigint_mul_u64(uint64_t* a, int32_t len, uint64_t factor);
void libcore_rust_bigint_mul(const uint64_t* a, int32_t len_a,
                             const uint64_t* b, int32_t len_b,
                             uint64_t* result, int32_t len_res);
uint32_t libcore_rust_bigint_append_dec_digit(uint64_t* a, int32_t len, uint64_t digit);
void libcore_rust_bigint_shl(uint64_t* a, int32_t len, int32_t shift);
int32_t libcore_rust_bigint_highest_bit(const uint64_t* a, int32_t len);
int32_t libcore_rust_bigint_lowest_bit(const uint64_t* a, int32_t len);

/* Lexical path canonicalization */
int32_t libcore_rust_canonicalize_lexical(const uint8_t* path, size_t path_len,
                                          uint8_t* out, size_t out_cap,
                                          size_t* out_len);

/* Crypto / security utilities */
int32_t libcore_rust_ct_memcmp(const uint8_t* a, const uint8_t* b, size_t len);
void libcore_rust_secure_zero(uint8_t* ptr, size_t len);
int32_t libcore_rust_hex_encode(const uint8_t* src, size_t len,
                                uint8_t* dst, size_t dst_cap);

/* Numeric string validation helper */
int32_t libcore_rust_validate_float_str(const uint8_t* s, size_t len, bool* is_hex);

#ifdef __cplusplus
}
#endif

#endif /* LIBCORE_RUST_H_INCLUDED */
