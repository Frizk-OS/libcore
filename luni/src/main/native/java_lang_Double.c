/*
 * Copyright (C) 2005 The Android Open Source Project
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

#define LOG_TAG "Double"

#include "JNIHelp.h"
#include "libcore_c23.h"

#include <math.h>

static constexpr jlong kDoubleCanonicalNaN = 0x7ff8000000000000LL;

static jlong Double_doubleToLongBits(JNIEnv* env, jclass cls, jdouble val) {
    (void)env;
    (void)cls;
    return isnan(val) ? kDoubleCanonicalNaN : (jlong)libcore_double_to_bits(val);
}

static jlong Double_doubleToRawLongBits(JNIEnv* env, jclass cls, jdouble val) {
    (void)env;
    (void)cls;
    return (jlong)libcore_double_to_bits(val);
}

static jdouble Double_longBitsToDouble(JNIEnv* env, jclass cls, jlong val) {
    (void)env;
    (void)cls;
    return libcore_bits_to_double((uint64_t)val);
}

static JNINativeMethod gMethods[] = {
    LIBCORE_NATIVE_METHOD(Double, doubleToLongBits, "(D)J"),
    LIBCORE_NATIVE_METHOD(Double, doubleToRawLongBits, "(D)J"),
    LIBCORE_NATIVE_METHOD(Double, longBitsToDouble, "(J)D"),
};

int register_java_lang_Double(JNIEnv* env) {
    return jniRegisterNativeMethods(env, "java/lang/Double", gMethods, LIBCORE_NELEM(gMethods));
}
