/*
 * Copyright (C) 2012 The Android Open Source Project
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

#ifndef PORTABILITY_H_included
#define PORTABILITY_H_included

#if defined(__cplusplus) && !defined(typeof)
#define typeof(x) __typeof__(x)
#endif

#if defined(__APPLE__)

#include <AvailabilityMacros.h>
#include <libkern/OSByteOrder.h>
#define bswap_16 OSSwapInt16
#define bswap_32 OSSwapInt32
#define bswap_64 OSSwapInt64

#include <crt_externs.h>
#define environ (*_NSGetEnviron())

#define flock64 flock
#define ftruncate64 ftruncate
#define isnanf __inline_isnanf
#define lseek64 lseek
#define pread64 pread
#define pwrite64 pwrite

static inline int fdatasync(int fd) { return fsync(fd); }

#include <sys/socket.h>
#include <sys/types.h>
static inline ssize_t sendfile(int out_fd, int in_fd, off_t* offset, size_t count) {
  off_t in_out_count = count;
  int result = sendfile(in_fd, out_fd, *offset, &in_out_count, nullptr, 0);
  if (result == -1) {
    return -1;
  }
  return in_out_count;
}

#define _DARWIN_C_SOURCE
#include <sys/mman.h>
#undef _DARWIN_C_SOURCE
static inline int mincore(void* addr, size_t length, unsigned char* vec) {
  return mincore(addr, length, reinterpret_cast<char*>(vec));
}

#include <sys/param.h>
#include <sys/mount.h>
#define f_frsize f_bsize

#else

#include <byteswap.h>
#include <sys/sendfile.h>
#include <sys/statvfs.h>

#ifndef CAP_BLOCK_SUSPEND
#define CAP_BLOCK_SUSPEND 36

#ifdef CAP_LAST_CAP
#undef CAP_LAST_CAP
#define CAP_LAST_CAP CAP_BLOCK_SUSPEND
#endif

#endif

#endif

#endif  // PORTABILITY_H_included
