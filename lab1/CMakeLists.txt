cmake_minimum_required(VERSION 3.16)
project(lab1 LANGUAGES CXX)

add_library(lab1_core STATIC
    src/Fibonacci.cpp
    src/LRUCache.cpp
    src/LFUCache.cpp
)
target_include_directories(lab1_core PUBLIC include)
target_compile_features(lab1_core PUBLIC cxx_std_17)

add_executable(lab1 src/main.cpp)
target_link_libraries(lab1 PRIVATE lab1_core)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest CONFIG QUIET)
    if(NOT TARGET GTest::gtest_main)
        include(FetchContent)
        set(gtest_force_shared_crt ON CACHE BOOL "Use the shared CRT for Google Test")
        FetchContent_Declare(googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
            GIT_SHALLOW TRUE
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(lab1_tests
        tests/LRUCacheTest.cpp
        tests/LFUCacheTest.cpp
    )
    target_link_libraries(lab1_tests PRIVATE lab1_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(lab1_tests)
endif()
