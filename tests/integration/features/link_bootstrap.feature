Feature: Bootstrap SPI link negotiation
  The communication board and motor controller start with 18-byte SPI frames.
  The final configuration acknowledgment is the last frame in that format.

  Background:
    Given both boards are starting a new link session
    And the communication board requests four slots per transaction
    And the motor controller supports the requested configuration

  Scenario: Both boards switch framing after the final acknowledgment
    When the communication board and motor controller negotiate the link
    Then the bootstrap messages appear in this order:
      | Direction                             | Message              |
      | Communication board to controller     | LINK_CONFIG          |
      | Controller to communication board     | LINK_CONFIG_RESPONSE |
      | Communication board to controller     | LINK_CONFIG_CONFIRM  |
      | Controller to communication board     | LINK_CONFIG_ACK      |
    And every transaction up to and including the final acknowledgment uses 18-byte frames in both directions
    When the communication board starts the next transaction
    Then both boards use 66-byte frames

  Scenario: A lost final acknowledgment forces a fresh bootstrap
    Given the communication board has sent the configuration confirmation
    When the motor controller transmits the final acknowledgment but the communication board does not receive it
    And the acknowledgment deadline expires
    Then the communication board has not started an operational transaction
    And the communication board requests a controller reset
    When the controller reset completes
    And the communication board starts a fresh negotiation
    Then the communication board sends a new LINK_CONFIG using 18-byte framing
