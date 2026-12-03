/*
 * Copyright (C) 2006 The Android Open Source Project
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

#define LOG_TAG "StrictMath"

#include "../../external/fdlibm/fdlibm.h"

#include "JNIHelp.h"
#include "libcore_c23.h"

static jdouble StrictMath_sin(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_sin(a); }
static jdouble StrictMath_cos(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_cos(a); }
static jdouble StrictMath_tan(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_tan(a); }
static jdouble StrictMath_asin(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_asin(a); }
static jdouble StrictMath_acos(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_acos(a); }
static jdouble StrictMath_atan(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_atan(a); }
static jdouble StrictMath_exp(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_exp(a); }
static jdouble StrictMath_log(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_log(a); }
static jdouble StrictMath_sqrt(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_sqrt(a); }
static jdouble StrictMath_IEEEremainder(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return ieee_remainder(a, b); }
static jdouble StrictMath_floor(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_floor(a); }
static jdouble StrictMath_ceil(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_ceil(a); }
static jdouble StrictMath_rint(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_rint(a); }
static jdouble StrictMath_atan2(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return ieee_atan2(a, b); }
static jdouble StrictMath_pow(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return ieee_pow(a, b); }
static jdouble StrictMath_sinh(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_sinh(a); }
static jdouble StrictMath_tanh(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_tanh(a); }
static jdouble StrictMath_cosh(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_cosh(a); }
static jdouble StrictMath_log10(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_log10(a); }
static jdouble StrictMath_cbrt(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_cbrt(a); }
static jdouble StrictMath_expm1(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_expm1(a); }
static jdouble StrictMath_hypot(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return ieee_hypot(a, b); }
static jdouble StrictMath_log1p(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ieee_log1p(a); }
static jdouble StrictMath_nextafter(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return ieee_nextafter(a, b); }

static JNINativeMethod gMethods[] = {
    LIBCORE_NATIVE_METHOD(StrictMath, IEEEremainder, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, acos, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, asin, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, atan, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, atan2, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, cbrt, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, ceil, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, cos, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, cosh, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, exp, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, expm1, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, floor, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, hypot, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, log, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, log10, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, log1p, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, nextafter, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, pow, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, rint, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, sin, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, sinh, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, sqrt, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, tan, "!(D)D"),
    LIBCORE_NATIVE_METHOD(StrictMath, tanh, "!(D)D"),
};

void register_java_lang_StrictMath(JNIEnv* env) {
    jniRegisterNativeMethods(env, "java/lang/StrictMath", gMethods, LIBCORE_NELEM(gMethods));
}
