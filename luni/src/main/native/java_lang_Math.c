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

#define LOG_TAG "Math"

#include "JNIHelp.h"
#include "libcore_c23.h"

#include <math.h>

static jdouble Math_sin(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return sin(a); }
static jdouble Math_cos(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return cos(a); }
static jdouble Math_tan(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return tan(a); }
static jdouble Math_asin(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return asin(a); }
static jdouble Math_acos(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return acos(a); }
static jdouble Math_atan(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return atan(a); }
static jdouble Math_exp(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return exp(a); }
static jdouble Math_log(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return log(a); }
static jdouble Math_IEEEremainder(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return remainder(a, b); }
static jdouble Math_floor(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return floor(a); }
static jdouble Math_ceil(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return ceil(a); }
static jdouble Math_rint(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return rint(a); }
static jdouble Math_atan2(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return atan2(a, b); }
static jdouble Math_pow(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return pow(a, b); }
static jdouble Math_sinh(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return sinh(a); }
static jdouble Math_tanh(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return tanh(a); }
static jdouble Math_cosh(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return cosh(a); }
static jdouble Math_log10(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return log10(a); }
static jdouble Math_cbrt(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return cbrt(a); }
static jdouble Math_sqrt(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return sqrt(a); }
static jdouble Math_expm1(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return expm1(a); }
static jdouble Math_hypot(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return hypot(a, b); }
static jdouble Math_log1p(JNIEnv* env, jclass cls, jdouble a) { (void)env; (void)cls; return log1p(a); }
static jdouble Math_nextafter(JNIEnv* env, jclass cls, jdouble a, jdouble b) { (void)env; (void)cls; return nextafter(a, b); }

static JNINativeMethod gMethods[] = {
    LIBCORE_NATIVE_METHOD(Math, IEEEremainder, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(Math, acos, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, asin, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, atan, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, atan2, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(Math, cbrt, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, ceil, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, cos, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, cosh, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, exp, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, expm1, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, floor, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, hypot, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(Math, log, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, log10, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, log1p, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, nextafter, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(Math, pow, "!(DD)D"),
    LIBCORE_NATIVE_METHOD(Math, rint, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, sin, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, sinh, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, sqrt, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, tan, "!(D)D"),
    LIBCORE_NATIVE_METHOD(Math, tanh, "!(D)D"),
};

void register_java_lang_Math(JNIEnv* env) {
    jniRegisterNativeMethods(env, "java/lang/Math", gMethods, LIBCORE_NELEM(gMethods));
}
