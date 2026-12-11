# IntegralDriveLink v0.1 roadmap

Follow the milestones in order and review each one before starting the next. The [Outline protocol spec](https://outline.integralmotions.com/doc/controller-communication-board-internal-protocol-Y8uv2Uzqcd) defines behavior; this roadmap defines the implementation boundaries.

| Milestone | Starts with | Done when |
| --- | --- | --- |
| 1. Wire codec | Confirm the CRC variant and trailer byte order in Outline. | `NOP`, the four bootstrap messages, and transaction framing match independent byte vectors. Bad lengths and CRCs expose no messages. No session logic yet. |
| 2. Link bring-up | Connect the real C++ master and slave through simulated full-duplex SPI. | Both endpoints negotiate and switch framing at the agreed boundary. A lost final ACK requests a reset, and a new session starts cleanly. No motion traffic yet. |
| 3. Motion and reliable delivery | Add slot scheduling, periodic targets and feedback, and reliable ACK/retry handling. | Complete, fresh target sets are delivered together; stale or missing updates are detected; retries do not execute requests twice; position-offset handover works without interrupting periodic traffic. |
| 4. Control and diagnostics | Add state, fault, and calibration messages, link recovery, and UART log framing. | Both endpoints handle requests and events against a fake controller. Recovery never implicitly clears a fault or enables a motor. Log traffic stays off SPI. |
| 5. Settings and resources | Add scalar parameter access, then bounded bulk transfer, then startup settings sync. | Both endpoints stream the settings catalog and supported resources without whole-transfer buffers in DriveLink. Failed writes preserve committed data, and an incomplete restore never reports settings ready. |
| 6. Release validation | Run the full host suite, then bring up both boards in MotorDriver. | Host tests cover loss, corruption, and reconnects. Board tests verify transaction turnaround at the default service rate, RAM and stack use, and torque inhibition through reset and recovery. |

## Testing

- **Unit tests (`tests/unit/`):** Write GoogleTest cases before implementing each feature. Test individual components, including exact wire bytes and error cases.
- **Integration tests (`tests/integration/`):** Starting with link bring-up, review plain-English Gherkin scenarios before implementing the behavior. Run the real master and slave together over simulated SPI with a virtual clock. Choose the BDD runner when that work starts.

Keep the suites independently runnable so unit tests don't require BDD tooling.

Keep DriveLink pure C++20 with fixed-capacity or caller-owned buffers. Board drivers, persistent storage, and motor-control decisions stay in MotorDriver.
