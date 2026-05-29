cmake_minimum_required(VERSION 3.16)
project(libepub VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

option(BUILD_SHARED_LIBS "Build shared library" ON)
option(WITH_TESTS    "Build tests"    ON)
option(WITH_EXAMPLES "Build examples" ON)

find_package(LibXml2 REQUIRED)
find_package(ZLIB REQUIRED)

find_package(PkgConfig REQUIRED)
pkg_check_modules(MINIZIP REQUIRED minizip)

set(EPUB_SOURCES
    src/epub.c
    src/epub_error.c
    src/epub_metadata.c
    src/epub_nav.c
    src/epub_overlay.c
    src/epub_spine.c
    src/epub_util.c
    src/epub_writer.c
    src/epub_zip.c
)

add_library(epub ${EPUB_SOURCES})

target_include_directories(epub
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${LIBXML2_INCLUDE_DIR}
        ${MINIZIP_INCLUDE_DIRS}
)

target_link_libraries(epub
    PRIVATE
        ${LIBXML2_LIBRARIES}
        ${MINIZIP_LIBRARIES}
        ZLIB::ZLIB
)

if(WITH_EXAMPLES)
    foreach(example read_metadata create_epub extract_text convert_epub2to3)
        add_executable(${example} examples/${example}.c)
        target_link_libraries(${example} PRIVATE epub)
    endforeach()
endif()

if(WITH_TESTS)
    enable_testing()

    set(FIXTURE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")

    foreach(test_name test_open test_metadata test_spine test_nav test_write test_roundtrip)
        add_executable(${test_name} tests/${test_name}.c)
        target_link_libraries(${test_name} PRIVATE epub)
        target_compile_definitions(${test_name}
            PRIVATE FIXTURE_DIR="${FIXTURE_DIR}")
        add_test(NAME ${test_name} COMMAND ${test_name})
    endforeach()
endif()

include(GNUInstallDirs)

install(TARGETS epub
    EXPORT libepubTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY include/epub
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT libepubTargets
    FILE libepubConfig.cmake
    NAMESPACE libepub::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libepub
)
