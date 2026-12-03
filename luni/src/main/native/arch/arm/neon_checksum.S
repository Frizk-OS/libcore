/*
 * Copyright (C) 2026 The fRIZKos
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

/* uint32_t libcore_neon_adler32(uint32_t adler, const uint8_t* buf, size_t len) */
/* AAPCS volatile NEON regs only: q0-q3 (d0-d7) and q8-q15 (d16-d31). PIC-safe. */
    .global libcore_neon_adler32
    .type libcore_neon_adler32, %function
    .align 4
libcore_neon_adler32:
    cmp     r1, #0
    moveq   r0, #1
    bxeq    lr
    cmp     r2, #0
    bxeq    lr

    push    {r4-r7, lr}
    ubfx    r3, r0, #0, #16     /* s1 = adler & 0xffff */
    ubfx    r4, r0, #16, #16    /* s2 = adler >> 16 */

    /* Load NEON byte weights [16..1] via PC-relative adr (100% PIC-safe) */
    adr     r5, .Ladler_weights
    vld1.8  {d16, d17}, [r5]    /* d16 = [16..9], d17 = [8..1] */
    movw    r7, #5552           /* NMAX */

.Ladler_outer:
    cmp     r2, #0
    beq     .Ladler_done
    mov     r5, r2
    cmp     r5, r7
    movhi   r5, r7              /* chunk = min(len, 5552) */
    sub     r2, r2, r5

    cmp     r5, #16
    blo     .Ladler_chunk_scalar

    vmov.i32 q3, #0             /* acc_weighted (4x u32) */
    mov     r12, #0             /* scalar acc for sum(16 * s1_prev) */

.Ladler_16_loop:
    pld     [r1, #64]
    add     r12, r12, r3, lsl #4 /* r12 += 16 * s1_prev */
    vld1.8  {q0}, [r1]!         /* d0 = bytes[0..7], d1 = bytes[8..15] */

    /* Weighted sum: d0 * [16..9] + d1 * [8..1] */
    vmull.u8 q9, d0, d16
    vmull.u8 q10, d1, d17
    vpadal.u16 q3, q9
    vpadal.u16 q3, q10

    /* Sum of 16 bytes -> update r3 (s1) */
    vpaddl.u8 q1, q0            /* 8x u16 */
    vpaddl.u16 q1, q1           /* 4x u32 */
    vpadd.u32 d2, d2, d3        /* 2x u32 */
    vpadd.u32 d2, d2, d2        /* lane 0 = sum16 */
    vmov.32 r6, d2[0]
    add     r3, r3, r6

    sub     r5, r5, #16
    cmp     r5, #16
    bhs     .Ladler_16_loop

    /* Fold weighted sum q3 (d6, d7) + scalar r12 into r4 (s2) */
    vpadd.u32 d6, d6, d7
    vpadd.u32 d6, d6, d6
    vmov.32 r6, d6[0]
    add     r4, r4, r12
    add     r4, r4, r6

.Ladler_chunk_scalar:
    cmp     r5, #0
    beq     .Ladler_mod
.Ladler_scalar_loop:
    ldrb    r6, [r1], #1
    add     r3, r3, r6
    add     r4, r4, r3
    subs    r5, r5, #1
    bne     .Ladler_scalar_loop

.Ladler_mod:
    /* Reduce s1 (r3) and s2 (r4) modulo 65521 */
    movw    r6, #65521
.Lmod_s1:
    cmp     r3, r6
    subhs   r3, r3, r6
    bhs     .Lmod_s1
    movw    r12, #0x8071
    movt    r12, #0x8007
    umull   r5, r6, r4, r12
    lsr     r6, r6, #15
    movw    r5, #65521
    mls     r4, r6, r5, r4
    cmp     r4, r5
    subhs   r4, r4, r5
    b       .Ladler_outer

.Ladler_done:
    orr     r0, r3, r4, lsl #16
    pop     {r4-r7, pc}

    .balign 16
.Ladler_weights:
    .byte   16, 15, 14, 13, 12, 11, 10, 9
    .byte   8, 7, 6, 5, 4, 3, 2, 1
    .size libcore_neon_adler32, .-libcore_neon_adler32

/* void libcore_neon_xor_bytes(uint8_t* dst, const uint8_t* src, size_t len) */
    .global libcore_neon_xor_bytes
    .type libcore_neon_xor_bytes, %function
    .align 4
libcore_neon_xor_bytes:
    cmp     r2, #0
    bxeq    lr
    cmp     r2, #16
    blo     .Lxor_tail
.Lxor_16_loop:
    vld1.8  {q0}, [r0]
    vld1.8  {q1}, [r1]!
    veor    q0, q0, q1
    vst1.8  {q0}, [r0]!
    sub     r2, r2, #16
    cmp     r2, #16
    bhs     .Lxor_16_loop
.Lxor_tail:
    cmp     r2, #0
    bxeq    lr
    push    {r4, lr}
.Lxor_scalar:
    ldrb    r3, [r0]
    ldrb    r4, [r1], #1
    eor     r3, r3, r4
    strb    r3, [r0], #1
    subs    r2, r2, #1
    bne     .Lxor_scalar
    pop     {r4, pc}
    .size libcore_neon_xor_bytes, .-libcore_neon_xor_bytes

    .section .note.GNU-stack,"",%progbits
