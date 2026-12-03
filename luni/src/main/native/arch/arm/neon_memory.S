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

    .syntax unified
    .arch armv7-a
    .fpu neon
    .arm
    .text

/* void libcore_neon_swap_shorts(uint16_t* dst, const uint16_t* src, size_t count) */
    .global libcore_neon_swap_shorts
    .type libcore_neon_swap_shorts, %function
    .align 4
libcore_neon_swap_shorts:
    cmp     r2, #0
    bxeq    lr
    cmp     r2, #8
    blo     .Lswap_shorts_4
.Lswap_shorts_8_loop:
    pld     [r1, #64]
    vld1.16 {q0}, [r1]!
    vrev16.8 q0, q0
    vst1.16 {q0}, [r0]!
    sub     r2, r2, #8
    cmp     r2, #8
    bhs     .Lswap_shorts_8_loop
.Lswap_shorts_4:
    cmp     r2, #4
    blo     .Lswap_shorts_tail
    vld1.16 {d0}, [r1]!
    vrev16.8 d0, d0
    vst1.16 {d0}, [r0]!
    sub     r2, r2, #4
.Lswap_shorts_tail:
    cmp     r2, #0
    bxeq    lr
.Lswap_shorts_scalar:
    ldrh    r3, [r1], #2
    rev16   r3, r3
    strh    r3, [r0], #2
    subs    r2, r2, #1
    bne     .Lswap_shorts_scalar
    bx      lr
    .size libcore_neon_swap_shorts, .-libcore_neon_swap_shorts

/* void libcore_neon_swap_ints(uint32_t* dst, const uint32_t* src, size_t count) */
    .global libcore_neon_swap_ints
    .type libcore_neon_swap_ints, %function
    .align 4
libcore_neon_swap_ints:
    cmp     r2, #0
    bxeq    lr
    cmp     r2, #4
    blo     .Lswap_ints_tail
.Lswap_ints_4_loop:
    pld     [r1, #64]
    vld1.32 {q0}, [r1]!
    vrev32.8 q0, q0
    vst1.32 {q0}, [r0]!
    sub     r2, r2, #4
    cmp     r2, #4
    bhs     .Lswap_ints_4_loop
.Lswap_ints_tail:
    cmp     r2, #0
    bxeq    lr
.Lswap_ints_scalar:
    ldr     r3, [r1], #4
    rev     r3, r3
    str     r3, [r0], #4
    subs    r2, r2, #1
    bne     .Lswap_ints_scalar
    bx      lr
    .size libcore_neon_swap_ints, .-libcore_neon_swap_ints

/* void libcore_neon_swap_longs(uint64_t* dst, const uint64_t* src, size_t count) */
    .global libcore_neon_swap_longs
    .type libcore_neon_swap_longs, %function
    .align 4
libcore_neon_swap_longs:
    cmp     r2, #0
    bxeq    lr
    cmp     r2, #2
    blo     .Lswap_longs_tail
.Lswap_longs_2_loop:
    pld     [r1, #64]
    vld1.64 {q0}, [r1]!
    vrev64.8 q0, q0
    vst1.64 {q0}, [r0]!
    sub     r2, r2, #2
    cmp     r2, #2
    bhs     .Lswap_longs_2_loop
.Lswap_longs_tail:
    cmp     r2, #0
    bxeq    lr
    push    {r4, lr}
.Lswap_longs_scalar:
    ldr     r3, [r1], #4
    ldr     r4, [r1], #4
    rev     r3, r3
    rev     r4, r4
    str     r4, [r0], #4
    str     r3, [r0], #4
    subs    r2, r2, #1
    bne     .Lswap_longs_scalar
    pop     {r4, pc}
    .size libcore_neon_swap_longs, .-libcore_neon_swap_longs

/* void libcore_neon_memcpy_aligned(void* dst, const void* src, size_t bytes) */
    .global libcore_neon_memcpy_aligned
    .type libcore_neon_memcpy_aligned, %function
    .align 4
libcore_neon_memcpy_aligned:
    cmp     r2, #0
    bxeq    lr
    cmp     r2, #64
    blo     .Lmemcpy_16
.Lmemcpy_64_loop:
    pld     [r1, #128]
    vld1.8  {q0, q1}, [r1]!
    vld1.8  {q2, q3}, [r1]!
    vst1.8  {q0, q1}, [r0]!
    vst1.8  {q2, q3}, [r0]!
    sub     r2, r2, #64
    cmp     r2, #64
    bhs     .Lmemcpy_64_loop
.Lmemcpy_16:
    cmp     r2, #16
    blo     .Lmemcpy_tail
.Lmemcpy_16_loop:
    vld1.8  {q0}, [r1]!
    vst1.8  {q0}, [r0]!
    sub     r2, r2, #16
    cmp     r2, #16
    bhs     .Lmemcpy_16_loop
.Lmemcpy_tail:
    cmp     r2, #0
    bxeq    lr
.Lmemcpy_byte_loop:
    ldrb    r3, [r1], #1
    strb    r3, [r0], #1
    subs    r2, r2, #1
    bne     .Lmemcpy_byte_loop
    bx      lr
    .size libcore_neon_memcpy_aligned, .-libcore_neon_memcpy_aligned

    .section .note.GNU-stack,"",%progbits
