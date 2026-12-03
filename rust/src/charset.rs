// Copyright (C) 2026 The FRizkOS
// SPDX-License-Identifier: Apache-2.0

use core::slice;

const REPLACEMENT_CHAR: u16 = 0xFFFD;

#[inline]
const fn is_surrogate(ch: u16) -> bool {
    (ch & 0xF800) == 0xD800
}

#[inline]
const fn is_surrogate_lead(ch: u16) -> bool {
    (ch & 0xFC00) == 0xD800
}

#[inline]
const fn is_surrogate_trail(ch: u16) -> bool {
    (ch & 0xFC00) == 0xDC00
}

#[inline]
const fn get_supplementary(lead: u16, trail: u16) -> u32 {
    (((lead as u32) << 10) + (trail as u32))
        .wrapping_sub((0xD800u32 << 10) + 0xDC00u32 - 0x10000u32)
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_utf16_utf8_len(src: *const u16, src_len: usize) -> usize {
    if src.is_null() || src_len == 0 {
        return 0;
    }
    let chars = unsafe { slice::from_raw_parts(src, src_len) };
    let mut total = 0usize;
    let mut i = 0usize;
    while i < chars.len() {
        let ch = chars[i];
        if ch < 0x80 {
            total += 1;
        } else if ch < 0x800 {
            total += 2;
        } else if is_surrogate(ch) {
            let low = if i + 1 < chars.len() { chars[i + 1] } else { 0 };
            if is_surrogate_lead(ch) && is_surrogate_trail(low) {
                total += 4;
                i += 1;
            } else {
                total += 1; // '?'
            }
        } else {
            total += 3;
        }
        i += 1;
    }
    total
}

/// Converts UTF-16 `jchar` units to UTF-8 matching `java.nio.charset.Charsets.toUtf8Bytes`.
/// Returns 0 on success, -1 if `dst_cap` is insufficient (writes required length to `*out_len`),
/// or -2 on invalid null pointers.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_utf16_to_utf8(
    src: *const u16,
    src_len: usize,
    dst: *mut u8,
    dst_cap: usize,
    out_len: *mut usize,
) -> i32 {
    if out_len.is_null() {
        return -2;
    }
    if src_len == 0 {
        unsafe { *out_len = 0 };
        return 0;
    }
    if src.is_null() {
        return -2;
    }

    let chars = unsafe { slice::from_raw_parts(src, src_len) };
    let required = unsafe { libcore_rust_utf16_utf8_len(src, src_len) };
    unsafe { *out_len = required };

    if dst.is_null() || dst_cap < required {
        return -1;
    }

    let out = unsafe { slice::from_raw_parts_mut(dst, dst_cap) };
    let mut pos = 0usize;
    let mut i = 0usize;
    while i < chars.len() {
        let ch = chars[i];
        if ch < 0x80 {
            out[pos] = ch as u8;
            pos += 1;
        } else if ch < 0x800 {
            out[pos] = ((ch >> 6) | 0xC0) as u8;
            out[pos + 1] = ((ch & 0x3F) | 0x80) as u8;
            pos += 2;
        } else if is_surrogate(ch) {
            let low = if i + 1 < chars.len() { chars[i + 1] } else { 0 };
            if is_surrogate_lead(ch) && is_surrogate_trail(low) {
                let cp = get_supplementary(ch, low);
                out[pos] = ((cp >> 18) | 0xF0) as u8;
                out[pos + 1] = (((cp >> 12) & 0x3F) | 0x80) as u8;
                out[pos + 2] = (((cp >> 6) & 0x3F) | 0x80) as u8;
                out[pos + 3] = ((cp & 0x3F) | 0x80) as u8;
                pos += 4;
                i += 1;
            } else {
                out[pos] = b'?';
                pos += 1;
            }
        } else {
            out[pos] = ((ch >> 12) | 0xE0) as u8;
            out[pos + 1] = (((ch >> 6) & 0x3F) | 0x80) as u8;
            out[pos + 2] = ((ch & 0x3F) | 0x80) as u8;
            pos += 3;
        }
        i += 1;
    }

    unsafe { *out_len = pos };
    0
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_ascii_bytes_to_chars(
    src: *const u8,
    dst: *mut u16,
    len: usize,
) {
    if src.is_null() || dst.is_null() || len == 0 {
        return;
    }
    let s = unsafe { slice::from_raw_parts(src, len) };
    let d = unsafe { slice::from_raw_parts_mut(dst, len) };
    for (&b, out) in s.iter().zip(d.iter_mut()) {
        *out = if b <= 0x7F { b as u16 } else { REPLACEMENT_CHAR };
    }
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_latin1_bytes_to_chars(
    src: *const u8,
    dst: *mut u16,
    len: usize,
) {
    if src.is_null() || dst.is_null() || len == 0 {
        return;
    }
    let s = unsafe { slice::from_raw_parts(src, len) };
    let d = unsafe { slice::from_raw_parts_mut(dst, len) };
    for (&b, out) in s.iter().zip(d.iter_mut()) {
        *out = b as u16;
    }
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_chars_to_bytes(
    src: *const u16,
    dst: *mut u8,
    len: usize,
    max_valid: u16,
) {
    if src.is_null() || dst.is_null() || len == 0 {
        return;
    }
    let s = unsafe { slice::from_raw_parts(src, len) };
    let d = unsafe { slice::from_raw_parts_mut(dst, len) };
    for (&ch, out) in s.iter().zip(d.iter_mut()) {
        *out = if ch <= max_valid { ch as u8 } else { b'?' };
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_utf16_to_utf8_surrogates_and_lone() {
        // "A" + U+00E9 + U+4E2D + U+1F600 + lone lead D800 + "Z"
        let src: [u16; 7] = [0x0041, 0x00E9, 0x4E2D, 0xD83D, 0xDE00, 0xD800, 0x005A];
        let expected = b"A\xC3\xA9\xE4\xB8\xAD\xF0\x9F\x98\x80?Z";
        let len = unsafe { libcore_rust_utf16_utf8_len(src.as_ptr(), src.len()) };
        assert_eq!(len, expected.len());

        let mut dst = vec![0u8; len];
        let mut out_len = 0usize;
        let rc = unsafe {
            libcore_rust_utf16_to_utf8(
                src.as_ptr(),
                src.len(),
                dst.as_mut_ptr(),
                dst.len(),
                &mut out_len,
            )
        };
        assert_eq!(rc, 0);
        assert_eq!(out_len, expected.len());
        assert_eq!(&dst, expected);
    }

    #[test]
    fn test_ascii_and_latin1() {
        let bytes = [b'a', 0x7F, 0x80, 0xFF];
        let mut chars = [0u16; 4];
        unsafe { libcore_rust_ascii_bytes_to_chars(bytes.as_ptr(), chars.as_mut_ptr(), 4) };
        assert_eq!(chars, [b'a' as u16, 0x7F, 0xFFFD, 0xFFFD]);

        unsafe { libcore_rust_latin1_bytes_to_chars(bytes.as_ptr(), chars.as_mut_ptr(), 4) };
        assert_eq!(chars, [b'a' as u16, 0x7F, 0x80, 0xFF]);

        let mut back = [0u8; 4];
        unsafe { libcore_rust_chars_to_bytes(chars.as_ptr(), back.as_mut_ptr(), 4, 0x7F) };
        assert_eq!(back, [b'a', 0x7F, b'?', b'?']);
    }
}
