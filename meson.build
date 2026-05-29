project('libepub', 'c',
  version : '0.1.0',
  default_options : ['c_std=c99', 'warning_level=3'])

libxml2  = dependency('libxml-2.0')
zlib     = dependency('zlib')
minizip  = dependency('minizip')

epub_sources = files(
  'src/epub.c',
  'src/epub_error.c',
  'src/epub_metadata.c',
  'src/epub_nav.c',
  'src/epub_overlay.c',
  'src/epub_spine.c',
  'src/epub_util.c',
  'src/epub_writer.c',
  'src/epub_zip.c',
)

epub_inc = include_directories('include')

epub_lib = library('epub', epub_sources,
  include_directories : epub_inc,
  dependencies : [libxml2, zlib, minizip],
  install : true,
)

install_headers(
  'include/epub/epub.h',
  'include/epub/epub_types.h',
  'include/epub/epub_metadata.h',
  'include/epub/epub_spine.h',
  'include/epub/epub_nav.h',
  'include/epub/epub_writer.h',
  subdir : 'epub',
)

fixture_dir = meson.current_source_dir() / 'tests/fixtures'

if get_option('tests')
  foreach t : ['test_open', 'test_metadata', 'test_spine', 'test_nav', 'test_write', 'test_roundtrip']
    exe = executable(t, 'tests' / t + '.c',
      include_directories : epub_inc,
      link_with : epub_lib,
      c_args : ['-DFIXTURE_DIR="' + fixture_dir + '"'],
    )
    test(t, exe)
  endforeach
endif

if get_option('examples')
  foreach ex : ['read_metadata', 'create_epub', 'extract_text', 'convert_epub2to3']
    executable(ex, 'examples' / ex + '.c',
      include_directories : epub_inc,
      link_with : epub_lib,
    )
  endforeach
endif
