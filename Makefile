BUILD_DIR := build
INTEGRATION_BUILD_DIR ?= build-integration
GENERATOR := Unix Makefiles
BUILD_TYPE ?= Debug

DEPENDENCY_TESTS ?= OFF
DEPENDENCY_TESTS_OPTION := INTEGRAL_BUILD_DEPENDENCY_TESTS

TEST_LABEL := IntegralDriveLink

TOOLING_VERSION := main
TOOLING_REPOSITORY ?= IntegralMotions/CppTooling
TOOLING_URL := https://raw.githubusercontent.com/$(TOOLING_REPOSITORY)/$(TOOLING_VERSION)

include Common.mk

.PHONY: test-integration

test-integration:
	cmake -S . -B "$(INTEGRATION_BUILD_DIR)" -G "$(GENERATOR)" \
	-DCMAKE_BUILD_TYPE="$(BUILD_TYPE)" \
	-D$(DEPENDENCY_TESTS_OPTION)="OFF" \
	-DINTEGRALDRIVELINK_BUILD_TESTS=OFF \
	-DINTEGRALDRIVELINK_BUILD_INTEGRATION_TESTS=ON
	cmake --build "$(INTEGRATION_BUILD_DIR)" --target IntegralDriveLinkIntegrationTests --parallel
	ctest --test-dir "$(INTEGRATION_BUILD_DIR)" -L '^integration$$' --no-tests=error -V
