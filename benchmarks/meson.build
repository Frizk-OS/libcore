# Replaces benchmarks/Android.mk
caliper_prebuilt_jar = files('libs/caliper.jar')

if get_option('build_benchmarks') and have_java_tools
  benchmarks_jar = custom_target(
    'benchmarks_jar',
    output : ['benchmarks.jar', 'benchmarks.stamp'],
    depfile : 'benchmarks.d',
    depends : [core_jar_target, conscrypt_jar_target],
    command : [
      py3,
      src_root / 'scripts/build_java.py',
      'compile',
      '--javac', javac.full_path(),
      '--jar', jar_bin.full_path(),
      '--source-root', src_root,
      '--mode', 'lib',
      '--src-dir', 'benchmarks/src', 'support/src/test/java',
      '--patch-core-dir', meson.project_build_root() / 'java_classes/core',
      '--exports-file', meson.project_build_root() / 'java_classes/core.exports',
      '--classpath',
        meson.project_build_root() / 'conscrypt.jar',
        meson.current_source_dir() / 'libs/caliper.jar',
      '--classes-dir', meson.project_build_root() / 'java_classes/benchmarks',
      '--output', '@OUTPUT0@',
      '--stamp', '@OUTPUT1@',
      '--depfile', '@DEPFILE@',
    ],
  )
endif
