# Replaces luni/src/main/native/sub.mk and ARMv7 NEON / C23 fallback rules
neon_opt = get_option('enable_neon')
use_arm_neon = neon_opt.enabled() or (
  neon_opt.auto() and host_machine.cpu_family() == 'arm'
)

if use_arm_neon
  neon_sources = files(
    'arch/arm/neon_memory.S',
    'arch/arm/neon_charset.S',
    'arch/arm/neon_checksum.S',
  )
  message('NEON backend: ARMv7 32-bit NEON assembly')
else
  neon_sources = files('arch/neon_fallback.c')
  message('NEON backend: Portable C23 + Rust fallback')
endif

core_neon_lib = static_library(
  'core_neon',
  neon_sources,
  include_directories : inc_dirs,
  install : true,
  install_dir : arch_prefix / 'lib',
)

# Standalone C23 + NEON core archive (requires only jni.h typedefs)
core_c23_lib = static_library(
  'core_c23_core',
  files('cbigint.c'),
  rust_stamp_dep,
  include_directories : inc_dirs,
  link_with : [core_neon_lib],
  install : true,
  install_dir : arch_prefix / 'lib',
)

luni_native_sources = files(
  'AsynchronousSocketCloseMonitor.cpp',
  'ExecStrings.cpp',
  'IcuUtilities.cpp',
  'JniException.cpp',
  'NetworkUtilities.cpp',
  'Register.cpp',
  'ZipUtilities.cpp',
  'cbigint.c',
  'java_io_Console.cpp',
  'java_io_File.cpp',
  'java_io_ObjectStreamClass.cpp',
  'java_lang_Character.cpp',
  'java_lang_Double.c',
  'java_lang_Float.c',
  'java_lang_Math.c',
  'java_lang_ProcessManager.cpp',
  'java_lang_RealToString.cpp',
  'java_lang_StrictMath.c',
  'java_lang_StringToReal.cpp',
  'java_lang_System.cpp',
  'java_math_NativeBN.cpp',
  'java_nio_ByteOrder.c',
  'java_nio_charset_Charsets.cpp',
  'java_text_Bidi.cpp',
  'java_util_regex_Matcher.cpp',
  'java_util_regex_Pattern.cpp',
  'java_util_zip_Adler32.cpp',
  'java_util_zip_CRC32.cpp',
  'java_util_zip_Deflater.cpp',
  'java_util_zip_Inflater.cpp',
  'libcore_icu_AlphabeticIndex.cpp',
  'libcore_icu_DateIntervalFormat.cpp',
  'libcore_icu_ICU.cpp',
  'libcore_icu_NativeBreakIterator.cpp',
  'libcore_icu_NativeCollation.cpp',
  'libcore_icu_NativeConverter.cpp',
  'libcore_icu_NativeDecimalFormat.cpp',
  'libcore_icu_NativeIDN.cpp',
  'libcore_icu_NativeNormalizer.cpp',
  'libcore_icu_NativePluralRules.cpp',
  'libcore_icu_TimeZoneNames.cpp',
  'libcore_icu_Transliterator.cpp',
  'libcore_io_AsynchronousCloseMonitor.cpp',
  'libcore_io_Memory.cpp',
  'libcore_io_OsConstants.cpp',
  'libcore_io_Posix.cpp',
  'libcore_net_RawSocket.cpp',
  'org_apache_harmony_xml_ExpatParser.cpp',
  'readlink.cpp',
  'realpath.cpp',
  'sun_misc_Unsafe.c',
  'valueOf.cpp',
)
