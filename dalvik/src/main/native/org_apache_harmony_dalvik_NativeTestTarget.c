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

#define LOG_TAG "NativeTestTarget"

#include "JNIHelp.h"
#include "libcore_c23.h"

static void NativeTestTarget_emptyJniMethod0(JNIEnv* env, jobject obj) {
    (void)env;
    (void)obj;
}

static void NativeTestTarget_emptyJniMethod6(JNIEnv* env, jclass cls,
                                             int a, int b, int c, int d, int e, int f) {
    (void)env;
    (void)cls;
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)e;
    (void)f;
}

static void NativeTestTarget_emptyJniMethod6L(JNIEnv* env, jclass cls,
                                              jobject a, jarray b, jarray c,
                                              jobject d, jarray e, jarray f) {
    (void)env;
    (void)cls;
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)e;
    (void)f;
}

static void NativeTestTarget_emptyJniStaticMethod0(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
}

static void NativeTestTarget_emptyJniStaticMethod6(JNIEnv* env, jclass cls,
                                                   int a, int b, int c, int d, int e, int f) {
    (void)env;
    (void)cls;
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)e;
    (void)f;
}

static void NativeTestTarget_emptyJniStaticMethod6L(JNIEnv* env, jclass cls,
                                                    jobject a, jarray b, jarray c,
                                                    jobject d, jarray e, jarray f) {
    (void)env;
    (void)cls;
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)e;
    (void)f;
}

static void NativeTestTarget_emptyJniStaticSynchronizedMethod0(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
}

static void NativeTestTarget_emptyJniSynchronizedMethod0(JNIEnv* env, jclass cls) {
    (void)env;
    (void)cls;
}

static JNINativeMethod gMethods[] = {
    LIBCORE_NATIVE_METHOD(NativeTestTarget, emptyJniMethod0, "()V"),
    LIBCORE_NATIVE_METHOD(NativeTestTarget, emptyJniMethod6, "(IIIIII)V"),
    LIBCORE_NATIVE_METHOD(NativeTestTarget, emptyJniMethod6L,
                          "(Ljava/lang/String;[Ljava/lang/String;[[ILjava/lang/Object;[Ljava/lang/Object;[[[[Ljava/lang/Object;)V"),
    LIBCORE_NATIVE_METHOD(NativeTestTarget, emptyJniStaticMethod0, "()V"),
    LIBCORE_NATIVE_METHOD(NativeTestTarget, emptyJniStaticMethod6, "(IIIIII)V"),
    LIBCORE_NATIVE_METHOD(NativeTestTarget, emptyJniStaticMethod6L,
                          "(Ljava/lang/String;[Ljava/lang/String;[[ILjava/lang/Object;[Ljava/lang/Object;[[[[Ljava/lang/Object;)V"),
    LIBCORE_NATIVE_METHOD(NativeTestTarget, emptyJniStaticSynchronizedMethod0, "()V"),
    LIBCORE_NATIVE_METHOD(NativeTestTarget, emptyJniSynchronizedMethod0, "()V"),
};

int register_org_apache_harmony_dalvik_NativeTestTarget(JNIEnv* env) {
    return jniRegisterNativeMethods(env,
                                    "org/apache/harmony/dalvik/NativeTestTarget",
                                    gMethods, LIBCORE_NELEM(gMethods));
}
