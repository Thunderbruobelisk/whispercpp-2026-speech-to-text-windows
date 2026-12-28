project('whisper_cpp_2026', 'c', version : '1.9.6', default_options : ['c_std=c11', 'warning_level=3'])

c = meson.get_compiler('c')
deps = [dependency('threads')]

executable('whisper_cpp_2026', 'bin/main.c', 'src/input.c', 'src/options.c', dependencies : deps, install : true)
