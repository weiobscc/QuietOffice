cmake_minimum_required(VERSION 3.24)

project(QuietOffice VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTORCC OFF)

option(QO_BUILD_TESTS "Build QuietOffice tests" ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Test)

function(qo_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8 /permissive-)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

include(FetchContent)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(MZ_COMPAT OFF CACHE BOOL "" FORCE)
set(MZ_ZLIB ON CACHE BOOL "" FORCE)
set(MZ_BZIP2 OFF CACHE BOOL "" FORCE)
set(MZ_LZMA OFF CACHE BOOL "" FORCE)
set(MZ_PPMD OFF CACHE BOOL "" FORCE)
set(MZ_ZSTD OFF CACHE BOOL "" FORCE)
set(MZ_PKCRYPT OFF CACHE BOOL "" FORCE)
set(MZ_WZAES OFF CACHE BOOL "" FORCE)
set(MZ_OPENSSL OFF CACHE BOOL "" FORCE)
set(MZ_LIBBSD OFF CACHE BOOL "" FORCE)
set(MZ_ICONV OFF CACHE BOOL "" FORCE)
set(MZ_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(MZ_BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(MZ_BUILD_FUZZ_TESTS OFF CACHE BOOL "" FORCE)
set(MZ_FETCH_LIBS ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    minizip_ng
    GIT_REPOSITORY https://github.com/zlib-ng/minizip-ng.git
    GIT_TAG 4.2.2
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(minizip_ng)

add_library(qo_core STATIC
    src/core/src/FileStore.cpp
)
target_include_directories(qo_core PUBLIC src/core/include)
target_link_libraries(qo_core PUBLIC Qt6::Core)
target_compile_features(qo_core PUBLIC cxx_std_20)
qo_enable_warnings(qo_core)

add_library(qo_ooxml STATIC
    src/ooxml/src/Package.cpp
    src/ooxml/src/XmlByteScanner.cpp
)
target_include_directories(qo_ooxml PUBLIC src/ooxml/include)
target_link_libraries(qo_ooxml PUBLIC qo_core Qt6::Core minizip-ng)
target_compile_features(qo_ooxml PUBLIC cxx_std_20)
qo_enable_warnings(qo_ooxml)

add_library(qo_writer_core STATIC
    src/writer/src/DocxBlockMap.cpp
    src/writer/src/DocxDocument.cpp
)
target_include_directories(qo_writer_core PUBLIC src/writer/include)
target_link_libraries(qo_writer_core PUBLIC qo_core qo_ooxml Qt6::Core)
target_compile_features(qo_writer_core PUBLIC cxx_std_20)
qo_enable_warnings(qo_writer_core)

add_executable(qo_poc_docx tools/poc_docx/main.cpp)
target_link_libraries(qo_poc_docx PRIVATE qo_writer_core)
qo_enable_warnings(qo_poc_docx)

if(QO_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
