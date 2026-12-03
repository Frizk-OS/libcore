// Copyright (C) 2026 The Android Open Source Project
// SPDX-License-Identifier: Apache-2.0

use core::ptr;
use core::slice;
use core::sync::atomic::{Ordering, compiler_fence};

/// Constant-time memory comparison. Returns 0 if equal, non-zero otherwise.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_ct_memcmp(
    a: *const u8,
    b: *const u8,
    len: usize,
) -> i32 {
    if len == 0 {
        return 0;
    }
    if a.is_null() || b.is_null() {
        return -1;
    }
    let sa = unsafe { slice::from_raw_parts(a, len) };
    let sb = unsafe { slice::from_raw_parts(b, len) };
    let mut diff: u8 = 0;
    for i in 0..len {
        let va = unsafe { ptr::read_volatile(&sa[i]) };
        let vb = unsafe { ptr::read_volatile(&sb[i]) };
        diff |= va ^ vb;
    }
    compiler_fence(Ordering::SeqCst);
    diff as i32
}

/// Securely zeroes sensitive key material without being elided by dead-store elimination.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_secure_zero(ptr_buf: *mut u8, len: usize) {
    if ptr_buf.is_null() || len == 0 {
        return;
    }
    for i in 0..len {
        unsafe { ptr::write_volatile(ptr_buf.add(i), 0u8) };
    }
    compiler_fence(Ordering::SeqCst);
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_hex_encode(
    src: *const u8,
    len: usize,
    dst: *mut u8,
    dst_cap: usize,
) -> i32 {
    const HEX: &[u8; 16] = b"0123456789abcdef";
    if len == 0 {
        return 0;
    }
    if src.is_null() || dst.is_null() || dst_cap < len.saturating_mul(2) {
        return -1;
    }
    let s = unsafe { slice::from_raw_parts(src, len) };
    let d = unsafe { slice::from_raw_parts_mut(dst, len * 2) };
    for (i, &b) in s.iter().enumerate() {
        d[i * 2] = HEX[(b >> 4) as usize];
        d[i * 2 + 1] = HEX[(b & 0x0F) as usize];
    }
    0
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_ct_memcmp_and_zero() {
        let mut a = [1u8, 2, 3, 4];
        let b = [1u8, 2, 3, 4];
        let c = [1u8, 2, 3, 5];
        unsafe {
            assert_eq!(libcore_rust_ct_memcmp(a.as_ptr(), b.as_ptr(), 4), 0);
            assert_ne!(libcore_rust_ct_memcmp(a.as_ptr(), c.as_ptr(), 4), 0);
            libcore_rust_secure_zero(a.as_mut_ptr(), 4);
            assert_eq!(a, [0u8; 4]);
        }
    }
}
