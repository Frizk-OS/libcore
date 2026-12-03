// Copyright (C) 2026 The Android Open Source Project
// SPDX-License-Identifier: Apache-2.0

use core::slice;

const ADLER_MOD: u32 = 65521;
const ADLER_NMAX: usize = 5552;

const fn make_crc32_tables() -> [[u32; 256]; 8] {
    let mut tables = [[0u32; 256]; 8];
    let mut i = 0usize;
    while i < 256 {
        let mut c = i as u32;
        let mut k = 0;
        while k < 8 {
            c = if (c & 1) != 0 {
                0xEDB88320 ^ (c >> 1)
            } else {
                c >> 1
            };
            k += 1;
        }
        tables[0][i] = c;
        i += 1;
    }

    let mut t = 1usize;
    while t < 8 {
        let mut j = 0usize;
        while j < 256 {
            let prev = tables[t - 1][j];
            tables[t][j] = tables[0][(prev & 0xFF) as usize] ^ (prev >> 8);
            j += 1;
        }
        t += 1;
    }
    tables
}

static CRC32_TABLES: [[u32; 256]; 8] = make_crc32_tables();

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_adler32(adler: u32, buf: *const u8, len: usize) -> u32 {
    if buf.is_null() {
        return 1;
    }
    if len == 0 {
        return adler;
    }

    let data = unsafe { slice::from_raw_parts(buf, len) };
    let mut s1 = adler & 0xFFFF;
    let mut s2 = (adler >> 16) & 0xFFFF;

    for chunk in data.chunks(ADLER_NMAX) {
        let mut chunks16 = chunk.chunks_exact(16);
        for block in chunks16.by_ref() {
            for &b in block {
                s1 += b as u32;
                s2 += s1;
            }
        }
        for &b in chunks16.remainder() {
            s1 += b as u32;
            s2 += s1;
        }
        s1 %= ADLER_MOD;
        s2 %= ADLER_MOD;
    }

    (s2 << 16) | s1
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn libcore_rust_crc32(crc: u32, buf: *const u8, len: usize) -> u32 {
    if buf.is_null() {
        return 0;
    }
    if len == 0 {
        return crc;
    }

    let data = unsafe { slice::from_raw_parts(buf, len) };
    let mut c = !crc;
    let mut chunks8 = data.chunks_exact(8);

    for block in chunks8.by_ref() {
        let lo = u32::from_le_bytes([block[0], block[1], block[2], block[3]]) ^ c;
        let hi = u32::from_le_bytes([block[4], block[5], block[6], block[7]]);
        c = CRC32_TABLES[7][(lo & 0xFF) as usize]
            ^ CRC32_TABLES[6][((lo >> 8) & 0xFF) as usize]
            ^ CRC32_TABLES[5][((lo >> 16) & 0xFF) as usize]
            ^ CRC32_TABLES[4][((lo >> 24) & 0xFF) as usize]
            ^ CRC32_TABLES[3][(hi & 0xFF) as usize]
            ^ CRC32_TABLES[2][((hi >> 8) & 0xFF) as usize]
            ^ CRC32_TABLES[1][((hi >> 16) & 0xFF) as usize]
            ^ CRC32_TABLES[0][((hi >> 24) & 0xFF) as usize];
    }

    for &b in chunks8.remainder() {
        c = CRC32_TABLES[0][((c ^ (b as u32)) & 0xFF) as usize] ^ (c >> 8);
    }

    !c
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_crc32_known_vector() {
        let msg = b"123456789";
        let crc = unsafe { libcore_rust_crc32(0, msg.as_ptr(), msg.len()) };
        assert_eq!(crc, 0xCBF43926);
    }

    #[test]
    fn test_adler32_known_vector() {
        let msg = b"Wikipedia";
        let adler = unsafe { libcore_rust_adler32(1, msg.as_ptr(), msg.len()) };
        assert_eq!(adler, 0x11E60398);
    }
}
