# IntegralDriveLink

Hardware-independent C++20 library for the internal communication link between Integral Motions motor controller and communication boards.

## Specification

[Controller ↔ Communication Board — Internal Protocol (Outline)](https://outline.integralmotions.com/doc/controller-communication-board-internal-protocol-Y8uv2Uzqcd)

[Servo Controller — Native State Machine (Outline)](https://outline.integralmotions.com/doc/servo-controller-native-state-machine-YZI9WtYJs7)

The Outline specification is the source of truth for protocol behavior and wire formats. The initial protocol version is v0.1 (`0x01`).

## Status

The `NOP` and four bootstrap message codecs and SPI transaction framing are implemented. Each frame appends a little-endian CRC16 from IntegralCoreUtilities after its message slots. Negotiation, scheduling, reliability, transfers, and hardware integration are not implemented yet.

See the [v0.1 roadmap](ROADMAP.md) for milestones and their completion criteria.

## Structure

- `include/IntegralDriveLink/`: Public C++ headers.
- `src/`: Library implementation.
- `tests/unit/`: Host-side GoogleTest unit tests.
- `tests/integration/`: Host-side Gherkin scenarios and native C++ step definitions.
- `.github/workflows/`: Shared Integral Motions C++ CI.

Board-specific SPI, DMA, GPIO, watchdog and motor-control integration belong in the respective firmware projects in [MotorDriver](https://github.com/IntegralMotions/MotorDriver), not in this library. The codec uses [IntegralCoreUtilities](https://github.com/IntegralMotions/IntegralCoreUtilities) v0.3.1 for binary encoding.

## Requirements

- C++20 compiler
- CMake 3.24 or newer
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

To run the optional integration suite without building or downloading GoogleTest:

```sh
make test-integration
```

Or use CMake directly:

```sh
cmake -S . -B build-integration -DINTEGRALDRIVELINK_BUILD_TESTS=OFF -DINTEGRALDRIVELINK_BUILD_INTEGRATION_TESTS=ON
cmake --build build-integration --target IntegralDriveLinkIntegrationTests --parallel
ctest --test-dir build-integration -L integration -V
```

CMake fetches the pinned CWT-Cucumber runner only when integration tests are enabled. Currently only the runner smoke scenario executes; the bootstrap scenarios are drafts for review.

To build without either host test suite:

```sh
cmake -S . -B build -DINTEGRALDRIVELINK_BUILD_TESTS=OFF
cmake --build build --parallel
```

## CMake integration

Consumers can use FetchContent and link against `IntegralDriveLink::IntegralDriveLink`. Pin the dependency to a released tag or commit when available. Host tests are disabled by default when this library is included as a subproject.

## CI and tooling

CI uses the shared [CppTooling](https://github.com/IntegralMotions/CppTooling) workflow. Make the `DEPENDENCY_TOKEN` Actions secret available to IntegralDriveLink, either as a repository secret or by including IntegralDriveLink in the organization secret's repository access list. The token needs read access to `IntegralMotions/IntegralCoreUtilities` (`Contents: read`). Without it, the workflow falls back to `GITHUB_TOKEN`, which only has access to IntegralDriveLink.
