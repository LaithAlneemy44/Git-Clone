cmake_minimum_required(VERSION 3.20)

project(GitClone LANGUAGES CXX)

add_executable(gitclone main.cpp)
target_compile_features(gitclone PRIVATE cxx_std_17)

