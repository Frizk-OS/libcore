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

/* void libcore_neon_ascii_bytes_to_chars(const uint8_t* src, uint16_t* dst, size_t count) */
/* AAPCS volatile NEON regs only: q0-q3 (d0-d7) and q8-q15 (d16-d31). */
    .global libcore_neon_ascii_bytes_to_chars
    .type libcore_neon_ascii_bytes_to_chars, %function
    .align 4
libcore_neon_ascii_bytes_to_chars:
    cmp     r2, #0
    bxeq    lr
    cmp     r2, #16
    blo     .Lascii_scalar
    movw    r3, #0xfffd
    vdup.16 q14, r3
.Lascii_16_loop:
    pld     [r0, #64]
    vld1.8  {q0}, [r0]!
    vclt.s8 q1, q0, #0          /* 0xff where byte >= 0x80 */
    vmovl.u8 q2, d0             /* zero-extend low 8 bytes */
    vmovl.u8 q3, d1             /* zero-extend high 8 bytes */
    vmovl.s8 q8, d2             /* sign-extend mask low 8 -> 0xffff or 0x0000 */
    vmovl.s8 q9, d3             /* sign-extend mask high 8 -> 0xffff or 0x0000 */
    vbsl    q8, q14, q2         /* pick 0xfffd if non-ASCII else widened byte */
    vbsl    q9, q14, q3
    vst1.16 {q8, q9}, [r1]!
    sub     r2, r2, #16
    cmp     r2, #16
    bhs     .Lascii_16_loop
.Lascii_scalar:
    cmp     r2, #0
    bxeq    lr
.Lascii_scalar_loop:
    ldrb    r3, [r0], #1
    tst     r3, #0x80
    movwne  r3, #0xfffd
    strh    r3, [r1], #2
    subs    r2, r2, #1
    bne     .Lascii_scalar_loop
    bx      lr
    .size libcore_neon_ascii_bytes_to_chars, .-libcore_neon_ascii_bytes_to_chars

/* void libcore_neon_latin1_bytes_to_chars(const uint8_t* src, uint16_t* dst, size_t count) */
    .global libcore_neon_latin1_bytes_to_chars
    .type libcore_neon_latin1_bytes_to_chars, %function
    .align 4
libcore_neon_latin1_bytes_to_chars:
    cmp     r2, #0
    bxeq    lr
    cmp     r2, #16
    blo     .Llatin1_scalar
.Llatin1_16_loop:
    pld     [r0, #64]
    vld1.8  {q0}, [r0]!
    vmovl.u8 q1, d0
    vmovl.u8 q2, d1
    vst1.16 {q1, q2}, [r1]!
    sub     r2, r2, #16
    cmp     r2, #16
    bhs     .Llatin1_16_loop
.Llatin1_scalar:
    cmp     r2, #0
    bxeq    lr
.Llatin1_scalar_loop:
    ldrb    r3, [r0], #1
    strh    r3, [r1], #2
    subs    r2, r2, #1
    bne     .Llatin1_scalar_loop
    bx      lr
    .size libcore_neon_latin1_bytes_to_chars, .-libcore_neon_latin1_bytes_to_chars

/* void libcore_neon_chars_to_bytes(const uint16_t* src, uint8_t* dst, size_t count, uint16_t max_valid) */
    .global libcore_neon_chars_to_bytes
    .type libcore_neon_chars_to_bytes, %function
    .align 4
libcore_neon_chars_to_bytes:
    cmp     r2, #0
    bxeq    lr
    uxth    r3, r3
    cmp     r2, #8
    blo     .Lc2b_scalar
    vdup.16 q14, r3             /* max_valid */
    vmov.i8 d31, #0x3f          /* '?' */
.Lc2b_8_loop:
    pld     [r0, #64]
    vld1.16 {q0}, [r0]!
    vcgt.u16 q1, q0, q14        /* 0xffff where ch > max_valid */
    vmovn.i16 d2, q0            /* narrow low 8 bits */
    vmovn.i16 d3, q1            /* narrow mask to 8-bit lanes */
    vbsl    d3, d31, d2         /* '?' if > max_valid else (uint8_t)ch */
    vst1.8  {d3}, [r1]!
    sub     r2, r2, #8
    cmp     r2, #8
    bhs     .Lc2b_8_loop
.Lc2b_scalar:
    cmp     r2, #0
    bxeq    lr
.Lc2b_scalar_loop:
    ldrh    r12, [r0], #2
    cmp     r12, r3
    movhi   r12, #0x3f
    strb    r12, [r1], #1
    subs    r2, r2, #1
    bne     .Lc2b_scalar_loop
    bx      lr
    .size libcore_neon_chars_to_bytes, .-libcore_neon_chars_to_bytes

    .section .note.GNU-stack,"",%progbits
