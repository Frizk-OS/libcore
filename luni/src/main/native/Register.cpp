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

#define LOG_TAG "libcore" // We'll be next to "dalvikvm" in the log; make the distinction clear.

#include "cutils/log.h"
#include "JniConstants.h"
#include "ScopedLocalFrame.h"

#include <cstdlib>

extern "C" {
void register_java_lang_Double(JNIEnv* env);
void register_java_lang_Float(JNIEnv* env);
void register_java_lang_Math(JNIEnv* env);
void register_java_lang_StrictMath(JNIEnv* env);
void register_java_nio_ByteOrder(JNIEnv* env);
void register_org_apache_harmony_dalvik_NativeTestTarget(JNIEnv* env);
void register_sun_misc_Unsafe(JNIEnv* env);
}

extern void register_java_io_Console(JNIEnv* env);
extern void register_java_io_File(JNIEnv* env);
extern void register_java_io_ObjectStreamClass(JNIEnv* env);
extern void register_java_lang_Character(JNIEnv* env);
extern void register_java_lang_ProcessManager(JNIEnv* env);
extern void register_java_lang_RealToString(JNIEnv* env);
extern void register_java_lang_StringToReal(JNIEnv* env);
extern void register_java_lang_System(JNIEnv* env);
extern void register_java_math_NativeBN(JNIEnv* env);
extern void register_java_nio_charset_Charsets(JNIEnv* env);
extern void register_java_text_Bidi(JNIEnv* env);
extern void register_java_util_regex_Matcher(JNIEnv* env);
extern void register_java_util_regex_Pattern(JNIEnv* env);
extern void register_java_util_zip_Adler32(JNIEnv* env);
extern void register_java_util_zip_CRC32(JNIEnv* env);
extern void register_java_util_zip_Deflater(JNIEnv* env);
extern void register_java_util_zip_Inflater(JNIEnv* env);
extern void register_libcore_icu_AlphabeticIndex(JNIEnv* env);
extern void register_libcore_icu_DateIntervalFormat(JNIEnv* env);
extern void register_libcore_icu_ICU(JNIEnv* env);
extern void register_libcore_icu_NativeBreakIterator(JNIEnv* env);
extern void register_libcore_icu_NativeCollation(JNIEnv* env);
extern void register_libcore_icu_NativeConverter(JNIEnv* env);
extern void register_libcore_icu_NativeDecimalFormat(JNIEnv* env);
extern void register_libcore_icu_NativeIDN(JNIEnv* env);
extern void register_libcore_icu_NativeNormalizer(JNIEnv* env);
extern void register_libcore_icu_NativePluralRules(JNIEnv* env);
extern void register_libcore_icu_TimeZoneNames(JNIEnv* env);
extern void register_libcore_icu_Transliterator(JNIEnv* env);
extern void register_libcore_io_AsynchronousCloseMonitor(JNIEnv* env);
extern void register_libcore_io_Memory(JNIEnv* env);
extern void register_libcore_io_OsConstants(JNIEnv* env);
extern void register_libcore_io_Posix(JNIEnv* env);
extern void register_libcore_net_RawSocket(JNIEnv* env);
extern void register_org_apache_harmony_xml_ExpatParser(JNIEnv* env);

// DalvikVM / ART calls this on startup, so we can statically register all our native methods.
int JNI_OnLoad(JavaVM* vm, void*) {
    JNIEnv* env = nullptr;
    if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK) {
        ALOGE("JavaVM::GetEnv() failed");
        std::abort();
    }

    ScopedLocalFrame localFrame(env);

    register_java_io_Console(env);
    register_java_io_File(env);
    register_java_io_ObjectStreamClass(env);
    register_java_lang_Character(env);
    register_java_lang_Double(env);
    register_java_lang_Float(env);
    register_java_lang_Math(env);
    register_java_lang_ProcessManager(env);
    register_java_lang_RealToString(env);
    register_java_lang_StrictMath(env);
    register_java_lang_StringToReal(env);
    register_java_lang_System(env);
    register_java_math_NativeBN(env);
    register_java_nio_ByteOrder(env);
    register_java_nio_charset_Charsets(env);
    register_java_text_Bidi(env);
    register_java_util_regex_Matcher(env);
    register_java_util_regex_Pattern(env);
    register_java_util_zip_Adler32(env);
    register_java_util_zip_CRC32(env);
    register_java_util_zip_Deflater(env);
    register_java_util_zip_Inflater(env);
    register_libcore_icu_AlphabeticIndex(env);
    register_libcore_icu_DateIntervalFormat(env);
    register_libcore_icu_ICU(env);
    register_libcore_icu_NativeBreakIterator(env);
    register_libcore_icu_NativeCollation(env);
    register_libcore_icu_NativeConverter(env);
    register_libcore_icu_NativeDecimalFormat(env);
    register_libcore_icu_NativeIDN(env);
    register_libcore_icu_NativeNormalizer(env);
    register_libcore_icu_NativePluralRules(env);
    register_libcore_icu_TimeZoneNames(env);
    register_libcore_icu_Transliterator(env);
    register_libcore_io_AsynchronousCloseMonitor(env);
    register_libcore_io_Memory(env);
    register_libcore_io_OsConstants(env);
    register_libcore_io_Posix(env);
    register_libcore_net_RawSocket(env);
    register_org_apache_harmony_dalvik_NativeTestTarget(env);
    register_org_apache_harmony_xml_ExpatParser(env);
    register_sun_misc_Unsafe(env);
    return JNI_VERSION_1_6;
}
