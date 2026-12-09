# Project conventions

- Use C++20 and the existing Integral Motions C++ naming and formatting conventions.
- Treat the [internal protocol specification in Outline](https://outline.integralmotions.com/doc/controller-communication-board-internal-protocol-Y8uv2Uzqcd) as the source of truth. Do not invent wire formats or change assigned identifiers without updating the specification.
- Keep the library hardware-independent. STM32 HAL, DMA, GPIO and board-specific motor-control integration belong in the consuming firmware.
- Reuse IntegralCommunication and IntegralCoreUtilities where appropriate; do not duplicate CRC or binary encoding helpers.
- Use Doxygen-style comments (`/** ... */`) to document public C++ APIs.
- Document ownership, lifetimes, error behavior, and concurrency requirements where relevant.
- Keep documentation concise and avoid restating what the declaration already makes obvious.
- Avoid adjacent function parameters of the same type when their roles can be confused; group related parameters into a clearly named configuration or parameter struct.
- Always use braces for control-flow bodies, including `if`, `else`, `for`, and `while`, even when the body is a single statement.
- Prefer blank lines between declarations, definitions, and other logical sections, following the spacing in the surrounding headers.
- Add host-side GoogleTest tests for new behavior; use explicit serialization instead of relying on packed C++ struct layout.
