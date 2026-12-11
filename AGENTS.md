# Project conventions

- Use C++20 and the existing Integral Motions C++ naming and formatting conventions.
- Treat the [internal protocol specification in Outline](https://outline.integralmotions.com/doc/controller-communication-board-internal-protocol-Y8uv2Uzqcd) as the source of truth. Do not invent wire formats or change assigned identifiers without updating the specification.
- Keep the library hardware-independent. STM32 HAL, DMA, GPIO and board-specific motor-control integration belong in the consuming firmware.
- Before adding helpers, check IntegralCoreUtilities, IntegralCommunication, and IntegralConfig for existing code. Put general-purpose utilities in the appropriate shared library; keep DriveLink-specific behavior here.
- Keep protocol paths heap-free. Prefer fixed-capacity or caller-owned buffers and document their limits and overflow behavior.
- Use Doxygen-style comments (`/** ... */`) to document public C++ APIs.
- Document ownership, lifetimes, error behavior, and concurrency requirements where relevant.
- Keep documentation concise and avoid restating what the declaration already makes obvious.
- Avoid adjacent function parameters of the same type when their roles can be confused; group related parameters into a clearly named configuration or parameter struct.
- Always use braces for control-flow bodies, including `if`, `else`, `for`, and `while`, even when the body is a single statement.
- Prefer blank lines between declarations, definitions, and other logical sections, following the spacing in the surrounding headers.
- Serialize explicitly rather than relying on packed C++ struct layout.

## Testing

- Test new behavior before implementing it. Derive expectations from Outline and ask for clarification when the spec is ambiguous. Run the new test and verify it fails for the expected behavioral reason, then implement and refactor with the test passing. Do not weaken assertions to fit the implementation.
- Use host-side GoogleTest for unit tests. Use independently derived golden byte vectors for wire-format tests, not output from the encoder under test.
- For future integration tests, agree on plain-English Gherkin scenarios before implementation. Exercise the real master and slave together over simulated full-duplex SPI with a virtual clock, and assert observable behavior. Defer choosing a BDD runner until integration work starts.
