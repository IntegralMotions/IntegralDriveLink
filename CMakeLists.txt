cmake_minimum_required(VERSION 3.24)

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
option(INTEGRALDRIVELINK_BUILD_INTEGRATION_TESTS "Build IntegralDriveLink host Gherkin integration tests" OFF)
option(INTEGRAL_BUILD_DEPENDENCY_TESTS "Build tests for IntegralMotions dependencies" OFF)

include(FetchContent)
if(NOT TARGET IntegralCoreUtilities::IntegralCoreUtilities)
    FetchContent_Declare(
        IntegralCoreUtilities
        GIT_REPOSITORY https://github.com/IntegralMotions/IntegralCoreUtilities.git
        GIT_TAG v0.3.1
    )
    FetchContent_MakeAvailable(IntegralCoreUtilities)
endif()

file(GLOB_RECURSE INTEGRALDRIVELINK_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cxx
)

file(GLOB_RECURSE INTEGRALDRIVELINK_HEADERS CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
)

add_library(IntegralDriveLink STATIC ${INTEGRALDRIVELINK_SOURCES} ${INTEGRALDRIVELINK_HEADERS})
add_library(IntegralDriveLink::IntegralDriveLink ALIAS IntegralDriveLink)

target_include_directories(IntegralDriveLink PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(IntegralDriveLink PUBLIC cxx_std_20)
target_link_libraries(IntegralDriveLink PRIVATE IntegralCoreUtilities::IntegralCoreUtilities)

if(INTEGRALDRIVELINK_BUILD_TESTS OR INTEGRALDRIVELINK_BUILD_INTEGRATION_TESTS)
    enable_testing()
endif()

if(INTEGRALDRIVELINK_BUILD_TESTS)
    find_package(GTest 1.14 QUIET)
    if(NOT TARGET GTest::gtest_main)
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

    file(GLOB_RECURSE INTEGRALDRIVELINK_TEST_SOURCES CONFIGURE_DEPENDS
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/unit/*.cpp
    )
    add_executable(IntegralDriveLinkTests ${INTEGRALDRIVELINK_TEST_SOURCES})
    target_link_libraries(IntegralDriveLinkTests PRIVATE
        IntegralDriveLink::IntegralDriveLink
        GTest::gtest_main
    )
    include(GoogleTest)
    gtest_discover_tests(IntegralDriveLinkTests PROPERTIES LABELS IntegralDriveLink)
endif()

if(INTEGRALDRIVELINK_BUILD_INTEGRATION_TESTS)
    if(CMAKE_CROSSCOMPILING)
        message(FATAL_ERROR "IntegralDriveLink integration tests require a native host build")
    endif()
    add_subdirectory(tests/integration)
endif()
