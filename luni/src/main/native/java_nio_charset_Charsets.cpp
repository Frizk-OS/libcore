/*
 * Copyright (C) 2010 The Android Open Source Project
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

#define LOG_TAG "String"

#include "JNIHelp.h"
#include "JniConstants.h"
#include "ScopedPrimitiveArray.h"
#include "jni.h"
#include "libcore_neon.h"
#include "libcore_rust.h"

#include <stdint.h>

static void Charsets_asciiBytesToChars(JNIEnv* env, jclass, jbyteArray javaBytes,
                                       jint offset, jint length, jcharArray javaChars) {
    ScopedByteArrayRO bytes(env, javaBytes);
    if (bytes.get() == nullptr) {
        return;
    }
    ScopedCharArrayRW chars(env, javaChars);
    if (chars.get() == nullptr) {
        return;
    }
    libcore_neon_ascii_bytes_to_chars(reinterpret_cast<const uint8_t*>(&bytes[offset]),
                                      reinterpret_cast<uint16_t*>(&chars[0]),
                                      static_cast<size_t>(length));
}

static void Charsets_isoLatin1BytesToChars(JNIEnv* env, jclass, jbyteArray javaBytes,
                                           jint offset, jint length, jcharArray javaChars) {
    ScopedByteArrayRO bytes(env, javaBytes);
    if (bytes.get() == nullptr) {
        return;
    }
    ScopedCharArrayRW chars(env, javaChars);
    if (chars.get() == nullptr) {
        return;
    }
    libcore_neon_latin1_bytes_to_chars(reinterpret_cast<const uint8_t*>(&bytes[offset]),
                                       reinterpret_cast<uint16_t*>(&chars[0]),
                                       static_cast<size_t>(length));
}

static jbyteArray charsToBytes(JNIEnv* env, jcharArray javaChars, jint offset,
                               jint length, jchar maxValidChar) {
    ScopedCharArrayRO chars(env, javaChars);
    if (chars.get() == nullptr) {
        return nullptr;
    }

    jbyteArray javaBytes = env->NewByteArray(length);
    ScopedByteArrayRW bytes(env, javaBytes);
    if (bytes.get() == nullptr) {
        return nullptr;
    }

    libcore_neon_chars_to_bytes(reinterpret_cast<const uint16_t*>(&chars[offset]),
                                reinterpret_cast<uint8_t*>(&bytes[0]),
                                static_cast<size_t>(length),
                                static_cast<uint16_t>(maxValidChar));
    return javaBytes;
}

static jbyteArray Charsets_toAsciiBytes(JNIEnv* env, jclass, jcharArray javaChars,
                                        jint offset, jint length) {
    return charsToBytes(env, javaChars, offset, length, 0x7f);
}

static jbyteArray Charsets_toIsoLatin1Bytes(JNIEnv* env, jclass, jcharArray javaChars,
                                            jint offset, jint length) {
    return charsToBytes(env, javaChars, offset, length, 0xff);
}

static jbyteArray Charsets_toUtf8Bytes(JNIEnv* env, jclass, jcharArray javaChars,
                                       jint offset, jint length) {
    ScopedCharArrayRO chars(env, javaChars);
    if (chars.get() == nullptr) {
        return nullptr;
    }

    const auto* src = reinterpret_cast<const uint16_t*>(&chars[offset]);
    const size_t srcLen = static_cast<size_t>(length);
    const size_t utf8Len = libcore_rust_utf16_utf8_len(src, srcLen);

    jbyteArray javaBytes = env->NewByteArray(static_cast<jsize>(utf8Len));
    if (javaBytes == nullptr) {
        return nullptr;
    }
    if (utf8Len == 0) {
        return javaBytes;
    }

    ScopedByteArrayRW outBytes(env, javaBytes);
    if (outBytes.get() == nullptr) {
        return nullptr;
    }
    size_t written = 0;
    if (libcore_rust_utf16_to_utf8(src, srcLen,
                                   reinterpret_cast<uint8_t*>(outBytes.get()),
                                   utf8Len, &written) != 0) {
        return nullptr;
    }
    return javaBytes;
}

static JNINativeMethod gMethods[] = {
    NATIVE_METHOD(Charsets, asciiBytesToChars, "([BII[C)V"),
    NATIVE_METHOD(Charsets, isoLatin1BytesToChars, "([BII[C)V"),
    NATIVE_METHOD(Charsets, toAsciiBytes, "([CII)[B"),
    NATIVE_METHOD(Charsets, toIsoLatin1Bytes, "([CII)[B"),
    NATIVE_METHOD(Charsets, toUtf8Bytes, "([CII)[B"),
};

void register_java_nio_charset_Charsets(JNIEnv* env) {
    jniRegisterNativeMethods(env, "java/nio/charset/Charsets", gMethods, NELEM(gMethods));
}
