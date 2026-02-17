cmake_minimum_required(VERSION 3.10.0)
project(Parse VERSION 0.1.0 LANGUAGES C CXX)

add_executable(Parse src/main.cc src/lexer.cc src/parser.cc)

include(CTest)
enable_testing()

