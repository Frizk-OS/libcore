// Copyright (C) 2026 The Android Open Source Project
// SPDX-License-Identifier: Apache-2.0

use core::slice;

/// Validates trimmed Java float/double string syntax (decimal or hex-float).
/// Returns 0 if syntactically valid, -1 if invalid.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_validate_float_str(
    s: *const u8,
    len: usize,
    is_hex: *mut bool,
) -> i32 {
    if !is_hex.is_null() {
        unsafe { *is_hex = false };
    }
    if s.is_null() || len == 0 {
        return -1;
    }
    let bytes = unsafe { slice::from_raw_parts(s, len) };
    let mut i = 0usize;
    if bytes[i] == b'+' || bytes[i] == b'-' {
        i += 1;
        if i >= len {
            return -1;
        }
    }

    let rest = &bytes[i..];
    if rest == b"NaN" || rest == b"Infinity" {
        return 0;
    }

    if rest.len() >= 2 && rest[0] == b'0' && (rest[1] == b'x' || rest[1] == b'X') {
        if !is_hex.is_null() {
            unsafe { *is_hex = true };
        }
        let mut j = 2usize;
        let mut saw_digit = false;
        while j < rest.len() && rest[j].is_ascii_hexdigit() {
            saw_digit = true;
            j += 1;
        }
        if j < rest.len() && rest[j] == b'.' {
            j += 1;
            while j < rest.len() && rest[j].is_ascii_hexdigit() {
                saw_digit = true;
                j += 1;
            }
        }
        if !saw_digit || j >= rest.len() || (rest[j] != b'p' && rest[j] != b'P') {
            return -1;
        }
        j += 1;
        if j < rest.len() && (rest[j] == b'+' || rest[j] == b'-') {
            j += 1;
        }
        let mut saw_exp = false;
        while j < rest.len() && rest[j].is_ascii_digit() {
            saw_exp = true;
            j += 1;
        }
        if !saw_exp {
            return -1;
        }
        if j < rest.len() && matches!(rest[j], b'f' | b'F' | b'd' | b'D') {
            j += 1;
        }
        return if j == rest.len() { 0 } else { -1 };
    }

    let mut j = 0usize;
    let mut saw_digit = false;
    while j < rest.len() && rest[j].is_ascii_digit() {
        saw_digit = true;
        j += 1;
    }
    if j < rest.len() && rest[j] == b'.' {
        j += 1;
        while j < rest.len() && rest[j].is_ascii_digit() {
            saw_digit = true;
            j += 1;
        }
    }
    if !saw_digit {
        return -1;
    }
    if j < rest.len() && (rest[j] == b'e' || rest[j] == b'E') {
        j += 1;
        if j < rest.len() && (rest[j] == b'+' || rest[j] == b'-') {
            j += 1;
        }
        let mut saw_exp = false;
        while j < rest.len() && rest[j].is_ascii_digit() {
            saw_exp = true;
            j += 1;
        }
        if !saw_exp {
            return -1;
        }
    }
    if j < rest.len() && matches!(rest[j], b'f' | b'F' | b'd' | b'D') {
        j += 1;
    }
    if j == rest.len() { 0 } else { -1 }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_float_validation() {
        let mut hex = false;
        unsafe {
            assert_eq!(libcore_rust_validate_float_str(b"-123.45e+6".as_ptr(), 10, &mut hex), 0);
            assert!(!hex);
            assert_eq!(libcore_rust_validate_float_str(b"0x1.8p1".as_ptr(), 7, &mut hex), 0);
            assert!(hex);
            assert_eq!(libcore_rust_validate_float_str(b"abc".as_ptr(), 3, &mut hex), -1);
        }
    }
}
