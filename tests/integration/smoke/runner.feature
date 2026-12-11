Feature: Native Gherkin runner

  Scenario: C++ steps can call the wire codec
    When the runner encodes a NOP slot
    Then the encoded slot has these properties:
      | Size in bytes | First byte |
      | 16            | 0          |
