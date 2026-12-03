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

#define LOG_TAG "Float"

#include "JNIHelp.h"
#include "libcore_c23.h"

#include <math.h>

static constexpr jint kFloatCanonicalNaN = 0x7fc00000;

static jint Float_floatToIntBits(JNIEnv* env, jclass cls, jfloat val) {
    (void)env;
    (void)cls;
    return isnan(val) ? kFloatCanonicalNaN : (jint)libcore_float_to_bits(val);
}

jint Float_floatToRawIntBits(JNIEnv* env, jclass cls, jfloat val) {
    (void)env;
    (void)cls;
    return (jint)libcore_float_to_bits(val);
}

jfloat Float_intBitsToFloat(JNIEnv* env, jclass cls, jint val) {
    (void)env;
    (void)cls;
    return libcore_bits_to_float((uint32_t)val);
}

static JNINativeMethod gMethods[] = {
    LIBCORE_NATIVE_METHOD(Float, floatToIntBits, "(F)I"),
    LIBCORE_NATIVE_METHOD(Float, floatToRawIntBits, "(F)I"),
    LIBCORE_NATIVE_METHOD(Float, intBitsToFloat, "(I)F"),
};

int register_java_lang_Float(JNIEnv* env) {
    return jniRegisterNativeMethods(env, "java/lang/Float", gMethods, LIBCORE_NELEM(gMethods));
}
