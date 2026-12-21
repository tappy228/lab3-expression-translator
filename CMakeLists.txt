cmake_minimum_required(VERSION 3.20)
project(lab3_expression_translator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab3_expression_translator
    main.cpp
    calculator.cpp
)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(lab3_tests
    tests.cpp
    calculator.cpp
)

target_link_libraries(lab3_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab3_tests)
