cmake_minimum_required(VERSION 3.16)

project(IntegralDriveLink VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(INTEGRALDRIVELINK_IS_TOP_LEVEL OFF)
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    set(INTEGRALDRIVELINK_IS_TOP_LEVEL ON)
endif()

option(INTEGRALDRIVELINK_BUILD_TESTS "Build IntegralDriveLink host tests" ${INTEGRALDRIVELINK_IS_TOP_LEVEL})
option(INTEGRAL_BUILD_DEPENDENCY_TESTS "Build tests for IntegralMotions dependencies" OFF)

file(GLOB_RECURSE INTEGRALDRIVELINK_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cxx
)

file(GLOB_RECURSE INTEGRALDRIVELINK_HEADERS CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
)

# Keep the empty scaffold buildable until the first implementation is added.
if(NOT INTEGRALDRIVELINK_SOURCES)
    set(_empty_source "${CMAKE_CURRENT_BINARY_DIR}/integraldrivelink_empty.cpp")
    file(WRITE "${_empty_source}" "// Empty library scaffold.\n")
    list(APPEND INTEGRALDRIVELINK_SOURCES "${_empty_source}")
endif()

add_library(IntegralDriveLink STATIC ${INTEGRALDRIVELINK_SOURCES} ${INTEGRALDRIVELINK_HEADERS})
add_library(IntegralDriveLink::IntegralDriveLink ALIAS IntegralDriveLink)

target_include_directories(IntegralDriveLink PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(IntegralDriveLink PUBLIC cxx_std_20)

if(INTEGRALDRIVELINK_BUILD_TESTS)
    find_package(GTest 1.14 QUIET)
    if(NOT TARGET GTest::gtest_main)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        )
        set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        if(MSVC)
            set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        endif()
        FetchContent_MakeAvailable(googletest)
    endif()

    enable_testing()
    file(GLOB_RECURSE INTEGRALDRIVELINK_TEST_SOURCES CONFIGURE_DEPENDS
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp
    )
    add_executable(IntegralDriveLinkTests ${INTEGRALDRIVELINK_TEST_SOURCES})
    target_link_libraries(IntegralDriveLinkTests PRIVATE
        IntegralDriveLink::IntegralDriveLink
        GTest::gtest_main
    )
    include(GoogleTest)
    gtest_discover_tests(IntegralDriveLinkTests PROPERTIES LABELS IntegralDriveLink)
endif()
