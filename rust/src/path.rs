// Copyright (C) 2026 The Android Open Source Project
// SPDX-License-Identifier: Apache-2.0

use core::slice;
use std::vec::Vec;

/// Lexical normalization of POSIX absolute/relative path (collapsing `//`, `.`, `..`).
/// Returns 0 on success, -1 if output buffer too small (`*out_len` set to required bytes),
/// or -2 on invalid arguments.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_canonicalize_lexical(
    path: *const u8,
    path_len: usize,
    out: *mut u8,
    out_cap: usize,
    out_len: *mut usize,
) -> i32 {
    if path.is_null() || out_len.is_null() || path_len == 0 {
        return -2;
    }

    let raw = unsafe { slice::from_raw_parts(path, path_len) };
    let is_abs = raw[0] == b'/';
    let mut stack: Vec<&[u8]> = Vec::new();

    for comp in raw.split(|&b| b == b'/') {
        if comp.is_empty() || comp == b"." {
            continue;
        }
        if comp == b".." {
            if !stack.is_empty() && *stack.last().unwrap() != b".." {
                stack.pop();
            } else if !is_abs {
                stack.push(b"..");
            }
        } else {
            stack.push(comp);
        }
    }

    let mut needed = if is_abs { 1usize } else { 0usize };
    for (idx, comp) in stack.iter().enumerate() {
        if idx > 0 {
            needed += 1;
        }
        needed += comp.len();
    }
    if !is_abs && stack.is_empty() {
        needed = 1; // "."
    }

    unsafe { *out_len = needed };
    if out.is_null() || out_cap < needed {
        return -1;
    }

    let dst = unsafe { slice::from_raw_parts_mut(out, out_cap) };
    let mut pos = 0usize;
    if is_abs {
        dst[pos] = b'/';
        pos += 1;
    }
    if !is_abs && stack.is_empty() {
        dst[pos] = b'.';
        pos += 1;
    } else {
        for (idx, comp) in stack.iter().enumerate() {
            if idx > 0 {
                dst[pos] = b'/';
                pos += 1;
            }
            dst[pos..pos + comp.len()].copy_from_slice(comp);
            pos += comp.len();
        }
    }
    unsafe { *out_len = pos };
    0
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_canonicalize_lexical() {
        let p = b"/a/b/../c//./d/";
        let mut buf = [0u8; 64];
        let mut len = 0usize;
        let rc = unsafe {
            libcore_rust_canonicalize_lexical(p.as_ptr(), p.len(), buf.as_mut_ptr(), buf.len(), &mut len)
        };
        assert_eq!(rc, 0);
        assert_eq!(&buf[..len], b"/a/c/d");
    }
}
