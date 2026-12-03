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

#define LOG_TAG "ByteOrder"

#include "JNIHelp.h"
#include "libcore_c23.h"

static jboolean ByteOrder_isLittleEndian(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__)
    return (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__) ? JNI_TRUE : JNI_FALSE;
#else
    const uint32_t probe = 1U;
    uint8_t first = 0;
    memcpy(&first, &probe, 1);
    return (first == 1U) ? JNI_TRUE : JNI_FALSE;
#endif
}

static JNINativeMethod gMethods[] = {
    LIBCORE_NATIVE_METHOD(ByteOrder, isLittleEndian, "!()Z"),
};

void register_java_nio_ByteOrder(JNIEnv* env) {
    jniRegisterNativeMethods(env, "java/nio/ByteOrder", gMethods, LIBCORE_NELEM(gMethods));
}
