// Copyright (C) 2026 The Android Open Source Project
// SPDX-License-Identifier: Apache-2.0

use core::slice;

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_simple_add(
    a: *mut u64,
    len_a: i32,
    val: u64,
) -> i32 {
    if a.is_null() || len_a <= 0 {
        return 0;
    }
    let limbs = unsafe { slice::from_raw_parts_mut(a, len_a as usize) };
    let (sum, mut carry) = limbs[0].overflowing_add(val);
    limbs[0] = sum;
    if !carry {
        return 0;
    }
    for limb in &mut limbs[1..] {
        let (s, c) = limb.overflowing_add(1);
        *limb = s;
        carry = c;
        if !carry {
            return 0;
        }
    }
    1
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_add(
    a: *mut u64,
    len_a: i32,
    b: *const u64,
    len_b: i32,
) -> i32 {
    if a.is_null() || b.is_null() || len_a <= 0 || len_b <= 0 {
        return 0;
    }
    let la = len_a as usize;
    let lb = (len_b as usize).min(la);
    let lhs = unsafe { slice::from_raw_parts_mut(a, la) };
    let rhs = unsafe { slice::from_raw_parts(b, lb) };

    let mut carry: u128 = 0;
    for i in 0..lb {
        let sum = (lhs[i] as u128) + (rhs[i] as u128) + carry;
        lhs[i] = sum as u64;
        carry = sum >> 64;
    }
    if carry == 0 {
        return 0;
    }
    for limb in &mut lhs[lb..] {
        let (s, c) = limb.overflowing_add(1);
        *limb = s;
        if !c {
            return 0;
        }
    }
    1
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_sub(
    a: *mut u64,
    len_a: i32,
    b: *const u64,
    len_b: i32,
) {
    if a.is_null() || b.is_null() || len_a <= 0 || len_b <= 0 {
        return;
    }
    let la = len_a as usize;
    let lb = (len_b as usize).min(la);
    let lhs = unsafe { slice::from_raw_parts_mut(a, la) };
    let rhs = unsafe { slice::from_raw_parts(b, lb) };

    let mut borrow: u64 = 0;
    for i in 0..lb {
        let (d1, b1) = lhs[i].overflowing_sub(rhs[i]);
        let (d2, b2) = d1.overflowing_sub(borrow);
        lhs[i] = d2;
        borrow = (b1 as u64) + (b2 as u64);
    }
    for limb in &mut lhs[lb..] {
        if borrow == 0 {
            break;
        }
        let (d, b1) = limb.overflowing_sub(borrow);
        *limb = d;
        borrow = b1 as u64;
    }
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_mul_u64(
    a: *mut u64,
    len: i32,
    factor: u64,
) -> u64 {
    if a.is_null() || len <= 0 {
        return 0;
    }
    let limbs = unsafe { slice::from_raw_parts_mut(a, len as usize) };
    let mut carry: u128 = 0;
    for limb in limbs.iter_mut() {
        let prod = (*limb as u128) * (factor as u128) + carry;
        *limb = prod as u64;
        carry = prod >> 64;
    }
    carry as u64
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_mul(
    a: *const u64,
    len_a: i32,
    b: *const u64,
    len_b: i32,
    result: *mut u64,
    len_res: i32,
) {
    if a.is_null() || b.is_null() || result.is_null() || len_a <= 0 || len_b <= 0 || len_res <= 0
    {
        return;
    }
    let la = len_a as usize;
    let lb = len_b as usize;
    let lr = len_res as usize;
    let lhs = unsafe { slice::from_raw_parts(a, la) };
    let rhs = unsafe { slice::from_raw_parts(b, lb) };
    let out = unsafe { slice::from_raw_parts_mut(result, lr) };
    out.fill(0);

    for (i, &av) in lhs.iter().enumerate() {
        if av == 0 {
            continue;
        }
        let mut carry: u128 = 0;
        for (j, &bv) in rhs.iter().enumerate() {
            let idx = i + j;
            if idx >= lr {
                break;
            }
            let prod = (av as u128) * (bv as u128) + (out[idx] as u128) + carry;
            out[idx] = prod as u64;
            carry = prod >> 64;
        }
        let mut k = i + lb;
        while carry != 0 && k < lr {
            let sum = (out[k] as u128) + carry;
            out[k] = sum as u64;
            carry = sum >> 64;
            k += 1;
        }
    }
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_append_dec_digit(
    a: *mut u64,
    len: i32,
    digit: u64,
) -> u32 {
    if a.is_null() || len <= 0 {
        return 0;
    }
    let limbs = unsafe { slice::from_raw_parts_mut(a, len as usize) };
    let mut carry: u128 = digit as u128;
    for limb in limbs.iter_mut() {
        let val = (*limb as u128) * 10u128 + carry;
        *limb = val as u64;
        carry = val >> 64;
    }
    carry as u32
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_shl(a: *mut u64, len: i32, shift: i32) {
    if a.is_null() || len <= 0 || shift <= 0 {
        return;
    }
    let n = len as usize;
    let limbs = unsafe { slice::from_raw_parts_mut(a, n) };
    let word_shift = (shift as usize) >> 6;
    let bit_shift = (shift as u32) & 63;

    if word_shift >= n {
        limbs.fill(0);
        return;
    }
    if word_shift > 0 {
        for i in (word_shift..n).rev() {
            limbs[i] = limbs[i - word_shift];
        }
        limbs[..word_shift].fill(0);
    }
    if bit_shift != 0 {
        let inv = 64 - bit_shift;
        for i in (1..n).rev() {
            limbs[i] = (limbs[i] << bit_shift) | (limbs[i - 1] >> inv);
        }
        limbs[0] <<= bit_shift;
    }
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_highest_bit(a: *const u64, len: i32) -> i32 {
    if a.is_null() || len <= 0 {
        return 0;
    }
    let limbs = unsafe { slice::from_raw_parts(a, len as usize) };
    for (idx, &val) in limbs.iter().enumerate().rev() {
        if val != 0 {
            let bit_in_limb = 64 - (val.leading_zeros() as i32);
            return bit_in_limb + 64 * (idx as i32);
        }
    }
    0
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_lowest_bit(a: *const u64, len: i32) -> i32 {
    if a.is_null() || len <= 0 {
        return 0;
    }
    let limbs = unsafe { slice::from_raw_parts(a, len as usize) };
    for (idx, &val) in limbs.iter().enumerate() {
        if val != 0 {
            let bit_in_limb = (val.trailing_zeros() as i32) + 1;
            return bit_in_limb + 64 * (idx as i32);
        }
    }
    0
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_bigint_compare(
    a: *const u64,
    len_a: i32,
    b: *const u64,
    len_b: i32,
) -> i32 {
    let mut la = if a.is_null() || len_a <= 0 {
        0usize
    } else {
        len_a as usize
    };
    let mut lb = if b.is_null() || len_b <= 0 {
        0usize
    } else {
        len_b as usize
    };
    let lhs = if la > 0 {
        unsafe { slice::from_raw_parts(a, la) }
    } else {
        &[]
    };
    let rhs = if lb > 0 {
        unsafe { slice::from_raw_parts(b, lb) }
    } else {
        &[]
    };

    while la > 0 && lhs[la - 1] == 0 {
        la -= 1;
    }
    while lb > 0 && rhs[lb - 1] == 0 {
        lb -= 1;
    }

    if la > lb {
        return 1;
    }
    if la < lb {
        return -1;
    }
    for i in (0..la).rev() {
        if lhs[i] > rhs[i] {
            return 1;
        }
        if lhs[i] < rhs[i] {
            return -1;
        }
    }
    0
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_mul_and_bits() {
        let a = [0xFFFFFFFFFFFFFFFFu64, 1u64];
        let b = [2u64];
        let mut res = [0u64; 3];
        unsafe {
            libcore_rust_bigint_mul(a.as_ptr(), 2, b.as_ptr(), 1, res.as_mut_ptr(), 3);
        }
        assert_eq!(res, [0xFFFFFFFFFFFFFFFEu64, 3u64, 0u64]);
        assert_eq!(unsafe { libcore_rust_bigint_highest_bit(res.as_ptr(), 3) }, 66);
        assert_eq!(unsafe { libcore_rust_bigint_lowest_bit(res.as_ptr(), 3) }, 2);
    }

    #[test]
    fn test_add_sub() {
        let mut a = [10u64, 0u64];
        let b = [5u64, 0u64];
        unsafe {
            assert_eq!(libcore_rust_bigint_add(a.as_mut_ptr(), 2, b.as_ptr(), 2), 0);
            assert_eq!(a[0], 15);
            libcore_rust_bigint_sub(a.as_mut_ptr(), 2, b.as_ptr(), 2);
            assert_eq!(a[0], 10);
        }
    }
}
