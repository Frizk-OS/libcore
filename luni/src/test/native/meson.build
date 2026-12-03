# Replaces NativeCode.mk libjavacoretests target
core_test_native_sources = files(
  'test_openssl_engine.cpp',
)

if get_option('build_full_jni') and have_cm11_headers
  javacoretests_lib = static_library(
    'javacoretests',
    core_test_native_sources,
    include_directories : inc_dirs,
    install : true,
    install_dir : arch_prefix / 'lib',
  )
endif
