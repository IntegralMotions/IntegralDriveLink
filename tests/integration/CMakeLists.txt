if(NOT TARGET cwt::cucumber)
    set(CUCUMBER_BUILD_TESTS_AND_EXAMPLES OFF)
    FetchContent_Declare(
        cwt-cucumber
        GIT_REPOSITORY https://github.com/ThoSe1990/cwt-cucumber.git
        GIT_TAG c090d2173aba4e03d569ba8f8f2b50ef73c95420 # 2.10
    )
    FetchContent_MakeAvailable(cwt-cucumber)
endif()

add_executable(IntegralDriveLinkIntegrationTests steps/RunnerSmokeSteps.cpp)
target_link_libraries(IntegralDriveLinkIntegrationTests PRIVATE IntegralDriveLink::IntegralDriveLink cwt::cucumber)

add_test(NAME IntegralDriveLink.RunnerSmoke
    COMMAND IntegralDriveLinkIntegrationTests "${CMAKE_CURRENT_SOURCE_DIR}/smoke/runner.feature")
set_tests_properties(IntegralDriveLink.RunnerSmoke PROPERTIES LABELS integration)
