cmake_minimum_required(VERSION 3.20)
project(sortierverfahren-projekt LANGUAGES CXX)


#
# --- Language standard -------------------------------------------------------
#
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)             # We use -std=c++20 but not -std=gnu++20


#
# --- Put executables AND the shared library directly into build/ -------------
#
# The executables must find the library at run time, so both go to the same
# place. (Windows: .dll = RUNTIME, Linux .so / macOS .dylib = LIBRARY.)
# The empty generator expression $<0:> stops multi-config generators
# (Visual Studio, Xcode) from adding Debug/ or Release/ subfolders.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/$<0:>)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/$<0:>)

# Windows only: export every function from the DLL without __declspec(dllexport).
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)


#
# --- Collect all .cpp files in src/ and its subdirectories --------------------
#
# The CMake Variable LIB_SOURCES contains all .cpp files of the library,
# that is, every .cpp file in the directory src/ AND its subdirectories
file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS src/*.cpp)


#
# --- Sanity check for AlPro: The main function belongs in demo/, never in src/ ---------
#
# This is done by checking the contents of every library source. Here, we do not allow
# text lines that start directly or after a few white spaces with 'int main(',
# with one or many white spaces after int and no or some white spaces after main.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${LIB_SOURCES})
foreach(src_file IN LISTS LIB_SOURCES)
    # line starts with (optional) whitespace, then int/void, whitespace, main,
    # and main is a whole word (so int mainly() or void main_menu() are fine)
    # Also, white spaces between main and ( are matched.
    file(STRINGS ${src_file} hits REGEX "^[ \t]*(int|void)[ \t]+main([^A-Za-z0-9_]|$)")
    if(hits)
        message(FATAL_ERROR "${src_file} contains main(). "
                            "main() belongs in demo/, not in src/.")
    endif()
endforeach()


#
# --- 1. Shared (dynamic) library from src/, compiled ONCE --------------------
#
add_library(project_lib SHARED ${LIB_SOURCES})
find_library(READLINE_LIBRARY readline REQUIRED)
target_link_libraries(project_lib PUBLIC ${READLINE_LIBRARY})
target_include_directories(project_lib
    PUBLIC  include                       # public headers: visible to demos
    PRIVATE src)                          # private headers: only for src/
# Add external libraries. With 'SYSTEM', we ignore compiler warnings from these libraries
target_include_directories(project_lib SYSTEM 
    PUBLIC  external)                     # third-party headers (may not exist yet)

if(MSVC)
    # Compiler options for the Microsoft C++ Compiler
    target_compile_options(project_lib PUBLIC /W4 /permissive-)
else()
    # Compiler options for g++ and clang++
    target_compile_options(project_lib PUBLIC -Wall -Wextra -Wpedantic)
endif()


#
# --- 2. One executable per file in examples/ -------------------------------------
#
# The CMake Variable DEMO_SOURCES contains every demo-cpp file,
# that is, every .cpp file in the directory examples/ but not its subdirectories
file(GLOB DEMO_SOURCES CONFIGURE_DEPENDS examples/*.cpp)

foreach(demo_file IN LISTS DEMO_SOURCES)
    # We extract the name of the demo, e.g. examples/hello.cpp -> hello
    cmake_path(GET demo_file STEM demo_name)
    # We want to (1) construct the executable from the src file.
    add_executable(${demo_name} ${demo_file})
    # and then (2) link our library into the executable
    target_link_libraries(${demo_name} PRIVATE project_lib)
endforeach()
