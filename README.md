# IntegralDriveLink

Hardware-independent C++20 library for the internal communication link between Integral Motions motor controller and communication boards.

## Specification

[Controller ↔ Communication Board — Internal Protocol (Outline)](https://outline.integralmotions.com/doc/controller-communication-board-internal-protocol-Y8uv2Uzqcd)

[Servo Controller — Native State Machine (Outline)](https://outline.integralmotions.com/doc/servo-controller-native-state-machine-YZI9WtYJs7)

The Outline specification is the source of truth for protocol behavior and wire formats. The initial protocol version is v0.1 (`0x01`).

## Status

Initial repository scaffold. No protocol messages, scheduling, reliability, transfers or hardware integration are implemented yet.

## Structure

- `include/IntegralDriveLink/`: Public C++ headers.
- `src/`: Library implementation.
- `tests/`: Host-side GoogleTest tests.
- `.github/workflows/`: Shared Integral Motions C++ CI.

Board-specific SPI, DMA, GPIO, watchdog and motor-control integration belong in the respective firmware projects in [MotorDriver](https://github.com/IntegralMotions/MotorDriver), not in this library. Reuse [IntegralCommunication](https://github.com/IntegralMotions/IntegralCommunication) and [IntegralCoreUtilities](https://github.com/IntegralMotions/IntegralCoreUtilities) when their functionality is required. Add pinned dependencies when implementation starts.

## Requirements

- C++20 compiler
- CMake 3.16 or newer
- Make (optional)
- GoogleTest for host tests (an installed package is used when available; otherwise CMake fetches v1.14.0)

## Build and test

```sh
make build
make test
```

Or use CMake directly:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

To build without host tests or downloading GoogleTest:

```sh
cmake -S . -B build -DINTEGRALDRIVELINK_BUILD_TESTS=OFF
cmake --build build --parallel
```

## CMake integration

Consumers can use FetchContent and link against `IntegralDriveLink::IntegralDriveLink`. Pin the dependency to a released tag or commit when available. Host tests are disabled by default when this library is included as a subproject.

## CI and tooling

CI uses the shared [CppTooling](https://github.com/IntegralMotions/CppTooling) workflow. The organization must allow the reusable workflow to be called from this repository. Private dependency access may require the existing `DEPENDENCY_TOKEN` secret once those dependencies are added.
