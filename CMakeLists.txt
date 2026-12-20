cmake_minimum_required(VERSION 3.20)

project(GitClone LANGUAGES CXX)

add_executable(lit src/main.cpp)
add_executable(lit_tests tests/output_test.cpp tests/run_test.cpp)

add_library(lit_lib src/output.cpp src/commands.cpp)

add_dependencies(lit_tests lit)

target_compile_features(lit_lib PUBLIC cxx_std_17)

target_compile_definitions(lit_tests PRIVATE LIT_PATH="$<TARGET_FILE:lit>")

target_include_directories(lit_lib PUBLIC src)

target_link_libraries(lit PRIVATE lit_lib)
target_link_libraries(lit_tests PRIVATE lit_lib GTest::gtest_main)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

find_program(IWYU_PATH NAMES include-what-you-use iwyu REQUIRED)

set_target_properties(lit_lib lit lit_tests PROPERTIES CXX_INCLUDE_WHAT_YOU_USE "${IWYU_PATH}")