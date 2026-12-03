/*
 * Copyright (C) 2007 The Android Open Source Project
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

#define LOG_TAG "Memory"

#include "JNIHelp.h"
#include "JniConstants.h"
#include "Portability.h"
#include "ScopedBytes.h"
#include "ScopedPrimitiveArray.h"
#include "UniquePtr.h"
#include "libcore_cxx23.hpp"
#include "libcore_neon.h"

#include <stdint.h>
#include <cstring>
#include <errno.h>
#include <stdlib.h>
#include <sys/mman.h>

#if defined(__arm__)
constexpr uintptr_t kLongAlignmentMask = 0x3;
#elif defined(__mips__)
constexpr uintptr_t kLongAlignmentMask = 0x7;
#elif defined(__i386__) || defined(__x86_64__) || defined(__aarch64__)
constexpr uintptr_t kLongAlignmentMask = 0x0;
#else
#error unknown load/store alignment restrictions for this architecture
#endif

template <typename T>
static inline T get_unaligned(const T* address) noexcept {
    T val{};
    std::memcpy(&val, address, sizeof(T));
    return val;
}

template <typename T>
static inline void put_unaligned(T* address, T v) noexcept {
    std::memcpy(address, &v, sizeof(T));
}

template <typename T>
static constexpr T cast(jlong address) noexcept {
    return reinterpret_cast<T>(static_cast<uintptr_t>(address));
}

static inline void swapShorts(jshort* dstShorts, const jshort* srcShorts, size_t count) noexcept {
    libcore_neon_swap_shorts(reinterpret_cast<uint16_t*>(dstShorts),
                             reinterpret_cast<const uint16_t*>(srcShorts),
                             count);
}

static inline void swapInts(jint* dstInts, const jint* srcInts, size_t count) noexcept {
    libcore_neon_swap_ints(reinterpret_cast<uint32_t*>(dstInts),
                           reinterpret_cast<const uint32_t*>(srcInts),
                           count);
}

static inline void swapLongs(jlong* dstLongs, const jlong* srcLongs, size_t count) noexcept {
    libcore_neon_swap_longs(reinterpret_cast<uint64_t*>(dstLongs),
                            reinterpret_cast<const uint64_t*>(srcLongs),
                            count);
}

static void Memory_memmove(JNIEnv* env, jclass, jobject dstObject, jint dstOffset,
                           jobject srcObject, jint srcOffset, jlong length) {
    ScopedBytesRW dstBytes(env, dstObject);
    if (dstBytes.get() == nullptr) {
        return;
    }
    ScopedBytesRO srcBytes(env, srcObject);
    if (srcBytes.get() == nullptr) {
        return;
    }
    std::memmove(dstBytes.get() + dstOffset, srcBytes.get() + srcOffset, static_cast<size_t>(length));
}

static jbyte Memory_peekByte(JNIEnv*, jclass, jlong srcAddress) {
    return *cast<const jbyte*>(srcAddress);
}

static void Memory_peekByteArray(JNIEnv* env, jclass, jlong srcAddress,
                                 jbyteArray dst, jint dstOffset, jint byteCount) {
    env->SetByteArrayRegion(dst, dstOffset, byteCount, cast<const jbyte*>(srcAddress));
}

#define PEEKER(SCALAR_TYPE, JNI_NAME, SWAP_TYPE, SWAP_FN) { \
    if (swap) { \
        Scoped ## JNI_NAME ## ArrayRW elements(env, dst); \
        if (elements.get() == nullptr) { \
            return; \
        } \
        const SWAP_TYPE* src = cast<const SWAP_TYPE*>(srcAddress); \
        SWAP_FN(reinterpret_cast<SWAP_TYPE*>(elements.get()) + dstOffset, src, static_cast<size_t>(count)); \
    } else { \
        const SCALAR_TYPE* src = cast<const SCALAR_TYPE*>(srcAddress); \
        env->Set ## JNI_NAME ## ArrayRegion(dst, dstOffset, count, src); \
    } \
}

static void Memory_peekCharArray(JNIEnv* env, jclass, jlong srcAddress, jcharArray dst,
                                 jint dstOffset, jint count, jboolean swap) {
    PEEKER(jchar, Char, jshort, swapShorts);
}

static void Memory_peekDoubleArray(JNIEnv* env, jclass, jlong srcAddress, jdoubleArray dst,
                                   jint dstOffset, jint count, jboolean swap) {
    PEEKER(jdouble, Double, jlong, swapLongs);
}

static void Memory_peekFloatArray(JNIEnv* env, jclass, jlong srcAddress, jfloatArray dst,
                                  jint dstOffset, jint count, jboolean swap) {
    PEEKER(jfloat, Float, jint, swapInts);
}

static void Memory_peekIntArray(JNIEnv* env, jclass, jlong srcAddress, jintArray dst,
                                jint dstOffset, jint count, jboolean swap) {
    PEEKER(jint, Int, jint, swapInts);
}

static void Memory_peekLongArray(JNIEnv* env, jclass, jlong srcAddress, jlongArray dst,
                                 jint dstOffset, jint count, jboolean swap) {
    PEEKER(jlong, Long, jlong, swapLongs);
}

static void Memory_peekShortArray(JNIEnv* env, jclass, jlong srcAddress, jshortArray dst,
                                  jint dstOffset, jint count, jboolean swap) {
    PEEKER(jshort, Short, jshort, swapShorts);
}

static void Memory_pokeByte(JNIEnv*, jclass, jlong dstAddress, jbyte value) {
    *cast<jbyte*>(dstAddress) = value;
}

static void Memory_pokeByteArray(JNIEnv* env, jclass, jlong dstAddress,
                                 jbyteArray src, jint offset, jint length) {
    env->GetByteArrayRegion(src, offset, length, cast<jbyte*>(dstAddress));
}

#define POKER(SCALAR_TYPE, JNI_NAME, SWAP_TYPE, SWAP_FN) { \
    if (swap) { \
        Scoped ## JNI_NAME ## ArrayRO elements(env, src); \
        if (elements.get() == nullptr) { \
            return; \
        } \
        const SWAP_TYPE* srcPtr = reinterpret_cast<const SWAP_TYPE*>(elements.get()) + srcOffset; \
        SWAP_FN(cast<SWAP_TYPE*>(dstAddress), srcPtr, static_cast<size_t>(count)); \
    } else { \
        env->Get ## JNI_NAME ## ArrayRegion(src, srcOffset, count, cast<SCALAR_TYPE*>(dstAddress)); \
    } \
}

static void Memory_pokeCharArray(JNIEnv* env, jclass, jlong dstAddress, jcharArray src,
                                 jint srcOffset, jint count, jboolean swap) {
    POKER(jchar, Char, jshort, swapShorts);
}

static void Memory_pokeDoubleArray(JNIEnv* env, jclass, jlong dstAddress, jdoubleArray src,
                                   jint srcOffset, jint count, jboolean swap) {
    POKER(jdouble, Double, jlong, swapLongs);
}

static void Memory_pokeFloatArray(JNIEnv* env, jclass, jlong dstAddress, jfloatArray src,
                                  jint srcOffset, jint count, jboolean swap) {
    POKER(jfloat, Float, jint, swapInts);
}

static void Memory_pokeIntArray(JNIEnv* env, jclass, jlong dstAddress, jintArray src,
                                jint srcOffset, jint count, jboolean swap) {
    POKER(jint, Int, jint, swapInts);
}

static void Memory_pokeLongArray(JNIEnv* env, jclass, jlong dstAddress, jlongArray src,
                                 jint srcOffset, jint count, jboolean swap) {
    POKER(jlong, Long, jlong, swapLongs);
}

static void Memory_pokeShortArray(JNIEnv* env, jclass, jlong dstAddress, jshortArray src,
                                  jint srcOffset, jint count, jboolean swap) {
    POKER(jshort, Short, jshort, swapShorts);
}

static jshort Memory_peekShort(JNIEnv*, jclass, jlong srcAddress, jboolean swap) {
    jshort result = *cast<const jshort*>(srcAddress);
    if (swap) {
        result = static_cast<jshort>(libcore::bswap16(static_cast<uint16_t>(result)));
    }
    return result;
}

static void Memory_pokeShort(JNIEnv*, jclass, jlong dstAddress, jshort value, jboolean swap) {
    if (swap) {
        value = static_cast<jshort>(libcore::bswap16(static_cast<uint16_t>(value)));
    }
    *cast<jshort*>(dstAddress) = value;
}

static jint Memory_peekInt(JNIEnv*, jclass, jlong srcAddress, jboolean swap) {
    jint result = *cast<const jint*>(srcAddress);
    if (swap) {
        result = static_cast<jint>(libcore::bswap32(static_cast<uint32_t>(result)));
    }
    return result;
}

static void Memory_pokeInt(JNIEnv*, jclass, jlong dstAddress, jint value, jboolean swap) {
    if (swap) {
        value = static_cast<jint>(libcore::bswap32(static_cast<uint32_t>(value)));
    }
    *cast<jint*>(dstAddress) = value;
}

static jlong Memory_peekLong(JNIEnv*, jclass, jlong srcAddress, jboolean swap) {
    const jlong* src = cast<const jlong*>(srcAddress);
    jlong result = ((static_cast<uintptr_t>(srcAddress) & kLongAlignmentMask) == 0)
        ? *src
        : get_unaligned<jlong>(src);
    if (swap) {
        result = static_cast<jlong>(libcore::bswap64(static_cast<uint64_t>(result)));
    }
    return result;
}

static void Memory_pokeLong(JNIEnv*, jclass, jlong dstAddress, jlong value, jboolean swap) {
    jlong* dst = cast<jlong*>(dstAddress);
    if (swap) {
        value = static_cast<jlong>(libcore::bswap64(static_cast<uint64_t>(value)));
    }
    if ((static_cast<uintptr_t>(dstAddress) & kLongAlignmentMask) == 0) {
        *dst = value;
    } else {
        put_unaligned<jlong>(dst, value);
    }
}

static void unsafeBulkCopy(jbyte* dst, const jbyte* src, jint byteCount,
                           jint sizeofElement, jboolean swap) noexcept {
    if (!swap) {
        libcore_neon_memcpy_aligned(dst, src, static_cast<size_t>(byteCount));
        return;
    }

    if (sizeofElement == 2) {
        swapShorts(reinterpret_cast<jshort*>(dst), reinterpret_cast<const jshort*>(src),
                   static_cast<size_t>(byteCount / 2));
    } else if (sizeofElement == 4) {
        swapInts(reinterpret_cast<jint*>(dst), reinterpret_cast<const jint*>(src),
                 static_cast<size_t>(byteCount / 4));
    } else if (sizeofElement == 8) {
        swapLongs(reinterpret_cast<jlong*>(dst), reinterpret_cast<const jlong*>(src),
                  static_cast<size_t>(byteCount / 8));
    }
}

static void Memory_unsafeBulkGet(JNIEnv* env, jclass, jobject dstObject, jint dstOffset,
                                 jint byteCount, jbyteArray srcArray, jint srcOffset,
                                 jint sizeofElement, jboolean swap) {
    ScopedByteArrayRO srcBytes(env, srcArray);
    if (srcBytes.get() == nullptr) {
        return;
    }
    jarray dstArray = reinterpret_cast<jarray>(dstObject);
    jbyte* dstBytes = reinterpret_cast<jbyte*>(env->GetPrimitiveArrayCritical(dstArray, nullptr));
    if (dstBytes == nullptr) {
        return;
    }
    jbyte* dst = dstBytes + dstOffset * sizeofElement;
    const jbyte* src = srcBytes.get() + srcOffset;
    unsafeBulkCopy(dst, src, byteCount, sizeofElement, swap);
    env->ReleasePrimitiveArrayCritical(dstArray, dstBytes, 0);
}

static void Memory_unsafeBulkPut(JNIEnv* env, jclass, jbyteArray dstArray, jint dstOffset,
                                 jint byteCount, jobject srcObject, jint srcOffset,
                                 jint sizeofElement, jboolean swap) {
    ScopedByteArrayRW dstBytes(env, dstArray);
    if (dstBytes.get() == nullptr) {
        return;
    }
    jarray srcArray = reinterpret_cast<jarray>(srcObject);
    const jbyte* srcBytes = reinterpret_cast<const jbyte*>(env->GetPrimitiveArrayCritical(srcArray, nullptr));
    if (srcBytes == nullptr) {
        return;
    }
    jbyte* dst = dstBytes.get() + dstOffset;
    const jbyte* src = srcBytes + srcOffset * sizeofElement;
    unsafeBulkCopy(dst, src, byteCount, sizeofElement, swap);
    env->ReleasePrimitiveArrayCritical(srcArray, const_cast<jbyte*>(srcBytes), 0);
}

static JNINativeMethod gMethods[] = {
    NATIVE_METHOD(Memory, memmove, "(Ljava/lang/Object;ILjava/lang/Object;IJ)V"),
    NATIVE_METHOD(Memory, peekByte, "!(J)B"),
    NATIVE_METHOD(Memory, peekByteArray, "(J[BII)V"),
    NATIVE_METHOD(Memory, peekCharArray, "(J[CIIZ)V"),
    NATIVE_METHOD(Memory, peekDoubleArray, "(J[DIIZ)V"),
    NATIVE_METHOD(Memory, peekFloatArray, "(J[FIIZ)V"),
    NATIVE_METHOD(Memory, peekInt, "!(JZ)I"),
    NATIVE_METHOD(Memory, peekIntArray, "(J[IIIZ)V"),
    NATIVE_METHOD(Memory, peekLong, "!(JZ)J"),
    NATIVE_METHOD(Memory, peekLongArray, "(J[JIIZ)V"),
    NATIVE_METHOD(Memory, peekShort, "!(JZ)S"),
    NATIVE_METHOD(Memory, peekShortArray, "(J[SIIZ)V"),
    NATIVE_METHOD(Memory, pokeByte, "!(JB)V"),
    NATIVE_METHOD(Memory, pokeByteArray, "(J[BII)V"),
    NATIVE_METHOD(Memory, pokeCharArray, "(J[CIIZ)V"),
    NATIVE_METHOD(Memory, pokeDoubleArray, "(J[DIIZ)V"),
    NATIVE_METHOD(Memory, pokeFloatArray, "(J[FIIZ)V"),
    NATIVE_METHOD(Memory, pokeInt, "!(JIZ)V"),
    NATIVE_METHOD(Memory, pokeIntArray, "(J[IIIZ)V"),
    NATIVE_METHOD(Memory, pokeLong, "!(JJZ)V"),
    NATIVE_METHOD(Memory, pokeLongArray, "(J[JIIZ)V"),
    NATIVE_METHOD(Memory, pokeShort, "!(JSZ)V"),
    NATIVE_METHOD(Memory, pokeShortArray, "(J[SIIZ)V"),
    NATIVE_METHOD(Memory, unsafeBulkGet, "(Ljava/lang/Object;II[BIIZ)V"),
    NATIVE_METHOD(Memory, unsafeBulkPut, "([BIILjava/lang/Object;IIZ)V"),
};

void register_libcore_io_Memory(JNIEnv* env) {
    jniRegisterNativeMethods(env, "libcore/io/Memory", gMethods, NELEM(gMethods));
}
