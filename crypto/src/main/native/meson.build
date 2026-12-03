# Replaces crypto/src/main/native/sub.mk and NativeCode.mk conscrypt targets
crypto_native_sources = files(
  'org_conscrypt_NativeCrypto.cpp',
)

if get_option('build_full_jni') and have_cm11_headers
  javacrypto_lib = static_library(
    'javacrypto',
    crypto_native_sources,
    c_args : ['-DJNI_JARJAR_PREFIX="com/android/"'],
    cpp_args : ['-DJNI_JARJAR_PREFIX="com/android/"'],
    include_directories : inc_dirs,
    install : true,
    install_dir : arch_prefix / 'lib',
  )

  conscrypt_jni_lib = static_library(
    'conscrypt_jni',
    crypto_native_sources,
    include_directories : inc_dirs,
    install : true,
    install_dir : arch_prefix / 'lib',
  )
endif
