project(
  'libcore-native',
  ['c', 'cpp'],
  version : '11.0.0',
  meson_version : '>=1.3.0',
  default_options : [
    'c_std=c23',
    'cpp_std=c++23',
    'warning_level=2',
    'buildtype=release',
  ],
)

fs = import('fs')

cc = meson.get_compiler('c')
cpp = meson.get_compiler('cpp')
py3 = find_program('python3', required : true, native : true)

src_root = meson.project_source_root()
cm11_opt = get_option('cm11_root')
if cm11_opt.startswith('/')
  cm11_root = cm11_opt
else
  cm11_root = src_root / cm11_opt
endif

if meson.is_cross_build()
  arch_prefix = 'target' / (host_machine.cpu() + '-neon')
else
  arch_prefix = 'host' / (host_machine.system() + '-' + host_machine.cpu_family())
endif

common_flags = [
  '-DHAVE_SYS_UIO_H=1',
  '-Dtypeof=__typeof__',
  '-Wno-unused-parameter',
  '-Wno-compound-token-split-by-macro',
]
if cc.get_id() == 'clang'
  common_flags += ['-fPIC']
endif

cm11_include_rel = [
  'libnativehelper/include',
  'libnativehelper/include/nativehelper',
  'system/core/include',
  'external/icu4c/common',
  'external/icu4c/i18n',
  'external/openssl/include',
  'external/expat/lib',
  'external/zlib',
  'external/fdlibm',
]

have_cm11_headers = fs.is_dir(cm11_root / 'libnativehelper/include/nativehelper')
cm11_inc_flags = []
foreach rel : cm11_include_rel
  p = cm11_root / rel
  if fs.is_dir(p)
    cm11_inc_flags += ['-I' + p]
  endif
endforeach

if host_machine.system() == 'android' and host_machine.cpu_family() == 'arm'
  bionic_sys_incs = [
    'bionic',
    'bionic/libc/include',
    'bionic/libc/arch-arm/include',
    'bionic/libc/kernel/common',
    'bionic/libc/kernel/arch-arm',
    'bionic/libm/include',
  ]
  stlport_inc = cm11_root / 'external/stlport/stlport'
  if fs.is_dir(stlport_inc)
    add_project_arguments(['-isystem', stlport_inc], language : ['cpp'])
  endif
  foreach rel : bionic_sys_incs
    p = cm11_root / rel
    if fs.is_dir(p)
      add_project_arguments(['-isystem', p], language : ['c', 'cpp'])
    endif
  endforeach
endif

add_project_arguments(common_flags + cm11_inc_flags, language : ['c', 'cpp'])

inc_dirs = include_directories(
  'include',
  'luni/src/main/native',
  'luni/src/main/native/arch',
  'rust/include',
)

install_headers(
  'include/libcore_c23.h',
  'include/libcore_cxx23.hpp',
  'rust/include/libcore_rust.h',
  'luni/src/main/native/arch/libcore_neon.h',
  subdir : 'libcore',
)

# -----------------------------------------------------------------------------
# Rust component (staticlib via Cargo)
# -----------------------------------------------------------------------------
rust_link_args = []
rust_stamp_dep = []

if get_option('enable_rust')
  cargo = find_program('cargo', required : true, native : true)
  rust_target = meson.get_external_property('rust_target', '')

  rust_srcs = files(
    'rust/Cargo.toml',
    'rust/include/libcore_rust.h',
    'rust/src/lib.rs',
    'rust/src/bigint.rs',
    'rust/src/charset.rs',
    'rust/src/checksum.rs',
    'rust/src/crypto_util.rs',
    'rust/src/number_parse.rs',
    'rust/src/path.rs',
  )

  rust_targets = custom_target(
    'libcore_rust',
    output : ['libcore_rust.a', 'libcore_rust.stamp.h'],
    depend_files : rust_srcs,
    install : true,
    install_dir : [arch_prefix / 'lib', false],
    command : [
      py3,
      src_root / 'scripts/build_rust.py',
      '--cargo', cargo.full_path(),
      '--manifest', src_root / 'rust/Cargo.toml',
      '--target-dir', meson.project_build_root() / 'cargo_target',
      '--output', '@OUTPUT0@',
      '--stamp', '@OUTPUT1@',
      '--rust-target', rust_target,
    ],
  )
  rust_stamp_dep = [rust_targets[1]]
  rust_link_args = [rust_targets[0].full_path()]
endif

# -----------------------------------------------------------------------------
# Native modules (replaces NativeCode.mk and all */sub.mk)
# -----------------------------------------------------------------------------
subdir('dalvik/src/main/native')
subdir('luni/src/main/native')
subdir('crypto/src/main/native')
subdir('luni/src/test/native')

if get_option('build_full_jni') and have_cm11_headers
  javacore_lib = static_library(
    'javacore',
    dalvik_native_sources + luni_native_sources,
    rust_stamp_dep,
    include_directories : inc_dirs,
    link_with : [core_neon_lib],
    install : true,
    install_dir : arch_prefix / 'lib',
  )
endif

# -----------------------------------------------------------------------------
# Java libraries & Javadoc (replaces Android.mk, JavaLibrary.mk, Docs.mk)
# -----------------------------------------------------------------------------
javac = find_program('javac', required : false, native : true)
jar_bin = find_program('jar', required : false, native : true)
javadoc_bin = find_program('javadoc', required : false, native : true)
have_java_tools = javac.found() and jar_bin.found()

if get_option('build_java') and have_java_tools
  dex_jar_target = custom_target(
    'dex_jar',
    build_by_default : true,
    output : 'dex.jar',
    depfile : 'dex_jar.d',
    install : true,
    install_dir : arch_prefix / 'framework',
    command : [
      py3,
      src_root / 'scripts/build_java.py',
      'compile',
      '--javac', javac.full_path(),
      '--jar', jar_bin.full_path(),
      '--source-root', src_root,
      '--mode', 'dex',
      '--src-dir', 'dex/src/main/java',
      '--release', '8',
      '--classes-dir', meson.project_build_root() / 'java_classes/dex',
      '--output', '@OUTPUT@',
      '--depfile', '@DEPFILE@',
    ],
  )

  core_jar_target = custom_target(
    'core_jar',
    build_by_default : true,
    output : ['core.jar', 'core.stamp'],
    depfile : 'core_jar.d',
    install : true,
    install_dir : [arch_prefix / 'framework', false],
    command : [
      py3,
      src_root / 'scripts/build_java.py',
      'compile',
      '--javac', javac.full_path(),
      '--jar', jar_bin.full_path(),
      '--source-root', src_root,
      '--mode', 'core',
      '--src-dir',
        'dalvik/src/main/java',
        'dex/src/main/java',
        'json/src/main/java',
        'luni/src/main/java',
        'xml/src/main/java',
        'libdvm/src/main/java',
      '--resource-dir',
        'crypto/src/main/java',
        'dalvik/src/main/java',
        'dex/src/main/java',
        'json/src/main/java',
        'libdvm/src/main/java',
        'luni/src/main/java',
        'xml/src/main/java',
      '--gen-hash-prop',
      '--exports-file', meson.project_build_root() / 'java_classes/core.exports',
      '--classes-dir', meson.project_build_root() / 'java_classes/core',
      '--output', '@OUTPUT0@',
      '--stamp', '@OUTPUT1@',
      '--depfile', '@DEPFILE@',
    ],
  )

  conscrypt_jar_target = custom_target(
    'conscrypt_jar',
    build_by_default : true,
    output : ['conscrypt.jar', 'conscrypt.stamp'],
    depfile : 'conscrypt_jar.d',
    depends : [core_jar_target],
    install : true,
    install_dir : [arch_prefix / 'framework', false],
    command : [
      py3,
      src_root / 'scripts/build_java.py',
      'compile',
      '--javac', javac.full_path(),
      '--jar', jar_bin.full_path(),
      '--source-root', src_root,
      '--mode', 'lib',
      '--src-dir', 'crypto/src/main/java',
      '--patch-core-dir', meson.project_build_root() / 'java_classes/core',
      '--exports-file', meson.project_build_root() / 'java_classes/core.exports',
      '--classes-dir', meson.project_build_root() / 'java_classes/conscrypt',
      '--output', '@OUTPUT0@',
      '--stamp', '@OUTPUT1@',
      '--depfile', '@DEPFILE@',
    ],
  )
endif

if get_option('build_docs') and javadoc_bin.found()
  libcore_docs_target = custom_target(
    'libcore_docs',
    build_by_default : true,
    output : 'libcore_docs.stamp',
    depfile : 'libcore_docs.d',
    command : [
      py3,
      src_root / 'scripts/build_java.py',
      'docs',
      '--javadoc', javadoc_bin.full_path(),
      '--source-root', src_root,
      '--output-dir', meson.project_build_root() / 'docs/libcore',
      '--stamp', '@OUTPUT@',
      '--depfile', '@DEPFILE@',
    ],
  )
endif

subdir('benchmarks')

# -----------------------------------------------------------------------------
# Native C23 / C++23 / NEON / Rust + Java tests
# -----------------------------------------------------------------------------
if get_option('build_tests') and have_cm11_headers
  if not meson.is_cross_build()
    host_sys_libs = ['-lpthread', '-ldl', '-lm']
    native_test_exe = executable(
      'libcore_native_tests',
      files('tests/native_test_main.cpp') + rust_stamp_dep,
      include_directories : inc_dirs,
      link_with : [core_c23_lib, core_neon_lib],
      link_args : rust_link_args + host_sys_libs,
      install : true,
      install_dir : arch_prefix / 'bin',
    )
    test('native_c23_cxx23_neon_rust', native_test_exe)

    if get_option('enable_rust')
      test(
        'cargo_rust_unit_tests',
        cargo,
        args : [
          'test',
          '--offline',
          '--manifest-path', src_root / 'rust/Cargo.toml',
          '--target-dir', meson.project_build_root() / 'cargo_target_test',
        ],
      )
    endif

    if get_option('build_java') and have_java_tools
      test(
        'java_jars_verification',
        py3,
        args : [
          src_root / 'scripts/build_java.py',
          'verify',
          '--dex-jar', dex_jar_target.full_path(),
          '--core-jar', core_jar_target[0].full_path(),
          '--conscrypt-jar', conscrypt_jar_target[0].full_path(),
        ],
        depends : [dex_jar_target, core_jar_target, conscrypt_jar_target],
      )
    endif
  else
    # Verify test compilation cleanly under cross-compilation as well
    static_library(
      'libcore_native_tests_obj',
      files('tests/native_test_main.cpp') + rust_stamp_dep,
      include_directories : inc_dirs,
    )
  endif
endif
