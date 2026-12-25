# Test Cases
## Door Locker Security System

## 1. Document Information

| Item | Description |
|---|---|
| Project | Door Locker Security System |
| Document | Software Test Cases |
| Document ID | TC-DLSS-001 |
| Author | Bahaa Magdy |
| Version | 1.1 |
| Date | 26 December 2026 |
| Status | Approved |
| Requirements baseline | Requirements.md v1.2 |
| Test plan baseline | Test-Plan.md v1.2 |
| Test conditions baseline | Test-Conditions.md v1.0 |
| Test design approach | Requirements-based and risk-based testing (ISTQB CTFL v4 principles) |
| Initial firmware baseline | `0c13cf141a5ca41d58840eb3ece71b31a1ca0d39` |
| QA documentation snapshot | `5b12e6d05a20431fbe397aaf61f8b9e76d50a8c1` |

## 2. Purpose and Test Basis

I designed this test suite to verify the Door Locker Security System against the approved educational requirements. It converts the 162 identified test conditions into 45 test case specifications, including parameterized cases for related inputs, configurations and authentication workflows.

The test basis consists of:

- [Requirements.md](Requirements.md), v1.2.
- [Test-Plan.md](Test-Plan.md), v1.2.
- [Test-Conditions.md](Test-Conditions.md), v1.0 (based on v1.1; v1.2 changes wording only and preserves the technical baseline).
- Final_Project.pdf — original instructor specification.
- HMI and Control ECU source code and Proteus simulation.
- [Legacy Test Cases](../Docs/Archive/Legacy-Test-Cases.md) — superseded preliminary test cases retained for historical reference only.

Expected results are derived from the approved requirements, not from current firmware behavior. These are test specifications, not execution results. Static findings and dynamically reproduced defects will be distinguished during reporting.

## 3. Test Case Conventions

Each test case has a unique `TC-xxx` identifier, associated requirement and condition IDs, verification approach, design technique, priority, preconditions, test data, step-level expected results, evidence guidance, actual result and execution status.

| Code | Verification approach |
|---|---|
| S | Static verification |
| C | Component testing |
| I | Component integration testing |
| E2E | End-to-end system testing |

| Priority | Description |
|---|---|
| P1 — High | Core functionality, authentication, integrity, timing or blocking dependency |
| P2 — Medium | Supporting functionality, driver behavior or supporting review |
| P3 — Low | Optional exploratory scenarios |

All test cases begin with the status **Not Run**. I will record each parameterized variant separately. The case-level status is Pass only when every required variant and observation satisfies the expected results; Fail if a required observation produces a confirmed mismatch; Blocked if an issue prevents a valid verdict and no confirmed failure has been recorded; Not Run for a case not yet executed. For partially executed parameterized cases, record each variant's status and actual result independently; do not count the case as fully executed or Passed until all required variants reach a verdict. A case that is blocked by another defect is not a failed execution of the dependent scenario.

Static review can result in a valid verification verdict without dynamic execution; static findings must be clearly identified as such. Statement/branch-oriented design is used to exercise relevant control-flow paths, not to claim measured code coverage. I will report quantitative structural coverage only when a suitable measurement method is available.

## 4. Test Preparation

### 4.1 Environment and evidence

Before executing dynamic tests:

1. Build both ECUs from the identified firmware baseline; record the commit, compiler/version, build configuration, exact firmware artifacts and Proteus version.
2. Load the matching builds into Proteus. Verify both ATmega32 clock settings are 8 MHz (TC-001).
3. Confirm LCD, keypad, UART, I2C EEPROM, motor driver and buzzer connections against the source configuration.
4. Identify the configured confirmation key and keypad layout. In the cases below, **[Enter]** means the actual designated confirmation key (record its keypad label; it is not a PC Enter key).
5. Establish the required EEPROM and system state independently for the selected case or variant.
6. Configure appropriate virtual probes, debugger/read-only inspection and simulation-time observations as required. Record the measurement resolution, exact configuration and evidence location.

Use a disposable simulation copy or documented snapshot for repeatable setup. An unchanged original firmware build must be used for baseline system tests. Where component testing requires isolated test firmware, identify its source/build separately and obtain any required change approval; harness results do not replace end-to-end verification of the original firmware. Any separately approved 100% PWM verification configuration must be identified and tracked (TC-033). Do not assume existing binary artifacts match the source.

If required observations are not possible with the available Proteus model or tools, record the evidence limitation and mark the affected test/variant Blocked rather than inferring a passing result. Use simulation time, not wall-clock time. Motor direction is assessed using the simulation model and direction signals; physical door position and quantitative physical RPM measurement are not required.

### 4.2 Repeatable system fixtures

| Fixture | Required state |
|---|---|
| F0 — Initial setup | Both ECUs running from the identified build; EEPROM contains no valid initialized password. Use an isolated clean EEPROM image or supported preparation method; verify the state and record it. |
| F1 — Initialized | A confirmed `12345` established through the actual initial creation/confirmation flow (TC-023); main menu shown; no active lockout, no motor activity. TC-024 provides separate internal UART/storage evidence for checks that require it. |
| F2 — Modified | F1 changed successfully via the normal authenticated change-password workflow (TC-034) to `67890`; main menu shown; no active lockout. |

Use the same firmware configuration when establishing a fixture and executing its test. Restore a verified state or recreate through the documented workflow before each independent variant. Do not simulate a successful workflow merely by manually seeding EEPROM as evidence of that workflow. If creating a prerequisite state fails, record the blocking defect and mark dependent tests Blocked at execution; independent static and component tests may continue.

### 4.3 Test data

The following synthetic data are defined in the approved test plan. Additional driver-specific values and input combinations are listed in the applicable cases.

| Data ID | Description | Example |
|---|---|---|
| TD-01 | Valid five-digit password | 12345 |
| TD-02 | Incorrect password | 54321 |
| TD-03 | Valid replacement password | 67890 |
| TD-04 | Mismatching confirmation | 11111 |
| TD-05 | Password containing leading zeros | 01234 |
| TD-06 | Minimum numeric pattern | 00000 |
| TD-07 | Maximum numeric pattern | 99999 |
| TD-08 | Short password input | 1234 |
| TD-09 | Excess password input | 123456 |
| TD-10 | Invalid input characters | Non-numeric keypad keys |
| TD-11 | Empty input | No digits entered |
| TD-12 | Authentication attempt boundaries | 1, 2 and 3 incorrect attempts |
| TD-13 | PWM test values | 0%, 50% and 100% duty cycle |
| TD-14 | Persisted credential | Previously confirmed password 12345 in EEPROM; restart both ECUs |
| TD-15 | Initial setup state | EEPROM with no valid initialized password |

### 4.4 Timing acceptance criteria

| Operation | Nominal time | Acceptable simulation-time range (inclusive) |
|---|---:|---:|
| Clockwise unlocking | 15 s | 14.5–15.5 s |
| Stationary holding phase | 3 s | 2.5–3.5 s |
| Anticlockwise locking | 15 s | 14.5–15.5 s |
| Buzzer activation | 60 s | 59–61 s |
| Lockout error message | 60 s | 59–61 s |

Measure each interval individually from observed state/signal transitions. LCD abbreviations are acceptable when readable, fit the 2×16 display and convey the correct state during the relevant operation. DRV-04 requires verification of 100% commanded PWM during both required rotation phases; the original 50% baseline is a documented deviation and may be retained for a separate demonstration.

### 4.5 Suggested execution sequence

1. Perform TC-001 through TC-010 static verification, prioritizing blocking and P1 checks.
2. Prepare the baseline environment and run the initial setup smoke scenario (TC-023); establish reliable fixtures.
3. Execute high-priority functional and integration cases as prerequisites allow: password storage, authentication, motor timing, modification, lockout and persistence.
4. Perform isolated component and integration checks (TC-011–TC-022) when the required harnesses are available; prioritize communication, timing and other dependency failures.
5. Perform TC-033 only with the separately approved 100% verification configuration; do not claim compliance from a 50% demonstration.
6. Complete remaining P2 checks, record evidence and review coverage. After authorized corrections, carry out confirmation and risk-based regression testing.

This is a proposed dependency-aware execution sequence rather than a fixed schedule. The test plan provides preliminary effort estimates; actual effort and harness readiness will be reviewed during test implementation.

## 5. Test Case Index

| ID | Title | Approach | Priority | Status |
|---|---|---|---|---|
| [TC-001](#tc-001) | Verify dual-MCU simulation and build configuration | S | P1 | Not Run |
| [TC-002](#tc-002) | Review layered architecture and ECU responsibilities | S | P1 | Not Run |
| [TC-003](#tc-003) | Review HMI peripheral configuration | S | P1 | Not Run |
| [TC-004](#tc-004) | Review Control ECU peripheral connections | S | P1 | Not Run |
| [TC-005](#tc-005) | Compare shared drivers across both ECUs | S | P2 | Not Run |
| [TC-006](#tc-006) | Verify reuse of course and fan controller drivers | S | P2 | Not Run |
| [TC-007](#tc-007) | Review I2C initialization interface | S | P2 | Not Run |
| [TC-008](#tc-008) | Review shared UART initialization interface | S | P1 | Not Run |
| [TC-009](#tc-009) | Review Timer1 interfaces, modes and interrupt implementation | S | P1 | Not Run |
| [TC-010](#tc-010) | Review buzzer driver interface and implementation | S | P2 | Not Run |
| [TC-011](#tc-011) | Verify GPIO input and output behavior | C | P2 | Not Run |
| [TC-012](#tc-012) | Verify LCD driver in the selected data mode | C, I | P2 | Not Run |
| [TC-013](#tc-013) | Verify keypad detection and key mapping | C, I | P2 | Not Run |
| [TC-014](#tc-014) | Verify motor rotation direction and stop | C, I | P1 | Not Run |
| [TC-015](#tc-015) | Verify Timer0 PWM control across representative commands | C, I | P1 | Not Run |
| [TC-016](#tc-016) | Verify external EEPROM read/write and integrity over I2C | C, I | P1 | Not Run |
| [TC-017](#tc-017) | Verify I2C configuration parameter application | C | P2 | Not Run |
| [TC-018](#tc-018) | Verify UART configuration and bidirectional data integrity | C, I | P1 | Not Run |
| [TC-019](#tc-019) | Verify Timer1 normal mode and overflow callback | C | P1 | Not Run |
| [TC-020](#tc-020) | Verify Timer1 compare mode and compare callback | C | P1 | Not Run |
| [TC-021](#tc-021) | Verify Timer1 deinitialization | C | P2 | Not Run |
| [TC-022](#tc-022) | Verify buzzer initialization, activation and deactivation | C, I | P2 | Not Run |
| [TC-023](#tc-023) | Create and confirm a valid five-digit password | E2E | P1 | Not Run |
| [TC-024](#tc-024) | Verify UART password submission and confirmed EEPROM storage | I, E2E | P1 | Not Run |
| [TC-025](#tc-025) | Reject incomplete password credentials | E2E | P1 | Not Run |
| [TC-026](#tc-026) | Handle additional digits beyond the five-digit boundary | E2E | P1 | Not Run |
| [TC-027](#tc-027) | Handle non-numeric keys in password entry | E2E | P1 | Not Run |
| [TC-028](#tc-028) | Accept valid numeric password partitions and leading zeros | E2E | P1 | Not Run |
| [TC-029](#tc-029) | Repeat creation after mismatching confirmations | I, E2E | P1 | Not Run |
| [TC-030](#tc-030) | Verify main menu options and unrelated key handling | E2E | P2 | Not Run |
| [TC-031](#tc-031) | Authorize door operation using the stored password | I, E2E | P1 | Not Run |
| [TC-032](#tc-032) | Verify door cycle direction, phase durations and LCD synchronization | E2E | P1 | Not Run |
| [TC-033](#tc-033) | Verify 100% commanded PWM during both rotation phases | I, E2E | P1 | Not Run |
| [TC-034](#tc-034) | Change password after valid existing-password authentication | I, E2E | P1 | Not Run |
| [TC-035](#tc-035) | Preserve the previous password through mismatching new entries | I, E2E | P1 | Not Run |
| [TC-036](#tc-036) | Apply five-digit numeric entry constraints during password modification | I, E2E | P1 | Not Run |
| [TC-037](#tc-037) | Verify old-password invalidation and new-password authorization | E2E | P1 | Not Run |
| [TC-038](#tc-038) | Verify successful authentication within the permitted attempts | E2E | P1 | Not Run |
| [TC-039](#tc-039) | Verify third incorrect attempt triggers the 60-second security lockout | I, E2E | P1 | Not Run |
| [TC-040](#tc-040) | Reject keypad input throughout security lockout | E2E | P1 | Not Run |
| [TC-041](#tc-041) | Recover to main menu and accept valid authentication after lockout | E2E | P1 | Not Run |
| [TC-042](#tc-042) | Reset consecutive incorrect-attempt count after successful authentication | E2E | P1 | Not Run |
| [TC-043](#tc-043) | Reuse stored password after MCU restart | I, E2E | P1 | Not Run |
| [TC-044](#tc-044) | Reuse stored password after simulated power cycle | I, E2E | P1 | Not Run |
| [TC-045](#tc-045) | Reuse a successfully modified password after restart | I, E2E | P1 | Not Run |

## 6. Static Verification

Review the configuration, architecture, interfaces and relationship to original course-driver implementations without executing firmware.

<a name="tc-001"></a>

### TC-001 — Verify dual-MCU simulation and build configuration

| Field | Details |
|---|---|
| Requirements | `SYS-01` |
| Test conditions | `COND-SYS-01a`, `COND-SYS-01b`, `COND-SYS-01c` |
| Approach | S |
| Priority | P1 |
| Test design technique | Static review |
| Preconditions | Source revision, both ECU project/build settings, Proteus schematic and MCU properties are available. |
| Test data / variants | No test input; expected ATmega32 and 8 MHz on both ECUs. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Open the baseline Proteus project and identify the two MCU instances. Record their model types. | Exactly two relevant MCU instances are ATmega32: HMI ECU and Control ECU. |
| 2 | Inspect the Clock Frequency property of each MCU. | Both are configured at 8 MHz. |
| 3 | Review the build target, clock definitions and relevant timing configuration for both firmware projects; compare with the simulation properties. | The firmware targets ATmega32 at 8 MHz and the build/clock assumptions agree with the simulation. Inconsistent clock assumptions are reported, not silently changed. |

**Evidence:** MCU property screenshots; paths and line references for build settings; recorded configuration.

**Actual result:** —  
**Status:** Not Run

<a name="tc-002"></a>

### TC-002 — Review layered architecture and ECU responsibilities

| Field | Details |
|---|---|
| Requirements | `SYS-02`, `SYS-03`, `SYS-04` |
| Test conditions | `COND-SYS-02a`, `COND-SYS-02b`, `COND-SYS-02c`, `COND-SYS-03d`, `COND-SYS-04a`, `COND-SYS-04b`, `COND-SYS-04c`, `COND-SYS-04d`, `COND-SYS-04e` |
| Approach | S |
| Priority | P1 |
| Test design technique | Architecture and source review |
| Preconditions | Both ECU source trees and architecture documentation at the baseline revision are available. |
| Test data / variants | Application, HAL and MCAL responsibilities; HMI versus Control responsibilities. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Inspect the directory structure and application-to-driver dependencies of the HMI ECU and Control ECU. | Both contain Application, HAL and MCAL layers; their responsibilities and dependencies are consistent with the layered design. |
| 2 | Trace keypad input, LCD output and message handling through the HMI application and supporting drivers. | The HMI is responsible for input/display; it does not perform password authorization or own EEPROM, motor or alarm decisions. |
| 3 | Trace password comparison and storage, door-operation decisions and alarm activation through the Control application to the relevant drivers. | The Control ECU owns password verification, EEPROM handling, motor control, alarm activation and system decisions. Record the code references for each responsibility. |
| 4 | Compare the implementation responsibilities with the documented architecture. | Interfaces between the layers and ECUs agree with the approved architecture; discrepancies are recorded. |

**Evidence:** Annotated source paths/line references and architecture review notes.

**Actual result:** —  
**Status:** Not Run

<a name="tc-003"></a>

### TC-003 — Review HMI peripheral configuration

| Field | Details |
|---|---|
| Requirements | `SYS-03`, `DRV-02`, `DRV-03` |
| Test conditions | `COND-SYS-03a`, `COND-SYS-03b`, `COND-DRV-02a`, `COND-DRV-02b`, `COND-DRV-02c`, `COND-DRV-02d`, `COND-DRV-03a`, `COND-DRV-03b`, `COND-DRV-03d` |
| Approach | S |
| Priority | P1 |
| Test design technique | Schematic and configuration review |
| Preconditions | Proteus schematic and HMI LCD/keypad driver configuration/header files are available. |
| Test data / variants | 2×16 LCD, 4×4 keypad and selected data mode. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Identify the LCD and keypad models and their MCU connections on the schematic. | A 2×16 character LCD and 4×4 keypad are connected to the HMI ECU. |
| 2 | Inspect LCD configuration, data/control pin mapping and selected 4-bit or 8-bit mode; compare with wiring and driver implementation. | The selected mode is supported by the driver, and control/data pins and directions match the schematic. |
| 3 | Inspect keypad row/column configuration and compare it with the schematic and expected key mapping. | All four rows and four columns connect to the configured HMI pins. No configuration/wiring mismatch is present. |

**Evidence:** Schematic screenshot and pin-mapping checklist, with selected LCD mode and source references.

**Actual result:** —  
**Status:** Not Run

<a name="tc-004"></a>

### TC-004 — Review Control ECU peripheral connections

| Field | Details |
|---|---|
| Requirements | `DRV-04`, `DRV-05`, `DRV-12` |
| Test conditions | `COND-DRV-04b`, `COND-DRV-04c`, `COND-DRV-05b`, `COND-DRV-12a`, `COND-DRV-12b` |
| Approach | S |
| Priority | P1 |
| Test design technique | Schematic and configuration review |
| Preconditions | Control ECU source configuration and Proteus schematic are available. |
| Test data / variants | Motor driver, M24C16 EEPROM, buzzer and pin configuration. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Trace motor direction and enable connections from the Control ECU through the L293D to the motor; compare with driver configuration. | The motor is controlled by the Control ECU; the direction and PWM enable mappings match the firmware pin configuration. |
| 2 | Trace the external EEPROM connections to the Control ECU and identify the I2C bus. | The external EEPROM is connected to the Control ECU over the configured I2C lines. |
| 3 | Trace the buzzer pin to the Control ECU and compare the wiring with the static pin configuration. | The buzzer is connected to the Control ECU at the statically configured pin. |

**Evidence:** Schematic screenshots and annotated source pin mappings.

**Actual result:** —  
**Status:** Not Run

<a name="tc-005"></a>

### TC-005 — Compare shared drivers across both ECUs

| Field | Details |
|---|---|
| Requirements | `DRV-01`, `DRV-07`, `DRV-08` |
| Test conditions | `COND-DRV-01a`, `COND-DRV-07a`, `COND-DRV-08a` |
| Approach | S |
| Priority | P2 |
| Test design technique | Source comparison |
| Preconditions | HMI and Control ECU driver source/header files at the same baseline are available. |
| Test data / variants | Variants: GPIO, UART and Timer1. Review each separately. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | For each driver, identify the source and header files actually included in both ECU builds and compare their interfaces and implementation. | Both ECUs use the same corresponding driver implementation. Record any differences and distinguish implementation differences from permitted application-level configuration. |
| 2 | Confirm the selected driver copies are those used by the two build targets, not inactive duplicates. | The shared driver implementation is the one compiled for both ECUs; discrepancies are documented per driver. |

**Evidence:** File comparison/diff and build-file references for each of the three variants.

**Actual result:** —  
**Status:** Not Run

<a name="tc-006"></a>

### TC-006 — Verify reuse of course and fan controller drivers

| Field | Details |
|---|---|
| Requirements | `DRV-01`, `DRV-02`, `DRV-04`, `DRV-05`, `DRV-06`, `DRV-07` |
| Test conditions | `COND-DRV-01b`, `COND-DRV-02f`, `COND-DRV-04a`, `COND-DRV-05a`, `COND-DRV-06a`, `COND-DRV-07b` |
| Approach | S |
| Priority | P2 |
| Test design technique | Reference comparison |
| Preconditions | Original course driver source or other reliable course reference is available for the variant under review; current baseline source is available. |
| Test data / variants | Variants: GPIO (DRV-01b), LCD (DRV-02f), fan controller DC motor (DRV-04a), external EEPROM (DRV-05a), I2C (DRV-06a), UART (DRV-07b). |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | For each variant, identify the original course/fan controller implementation and the corresponding project driver. Record the reference version or origin. | The reference is identifiable and suitable for comparison. If unavailable, mark that variant Blocked and record the evidence limitation. |
| 2 | Compare the interfaces, relevant implementation and documented adaptations to the current driver; record significant differences. | The driver is demonstrably based on the specified course or fan controller implementation. Adaptations are identified; functional similarity alone is not treated as evidence of reuse. |

**Evidence:** Reference location/version, source comparison and verdict per variant; missing originals explicitly recorded.

**Actual result:** —  
**Status:** Not Run

<a name="tc-007"></a>

### TC-007 — Review I2C initialization interface

| Field | Details |
|---|---|
| Requirements | `DRV-06` |
| Test conditions | `COND-DRV-06b`, `COND-DRV-06c`, `COND-DRV-06d` |
| Approach | S |
| Priority | P2 |
| Test design technique | Interface review |
| Preconditions | Control ECU I2C header and implementation are accessible. |
| Test data / variants | `void TWI_init(const TWI_ConfigType *Config_Ptr);`; fields `address` (`TWI_Address`), `bit_rate` (`TWI_BaudRate`). |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Inspect the declaration and definition of TWI_init and all relevant type definitions. | The initialization signature accepts a const pointer to TWI_ConfigType and returns void, as specified. |
| 2 | Inspect TWI_ConfigType and the two configuration types. | The fields are named address and bit_rate with their specified types; both types use an appropriate uint8, uint16, uint32 or enumeration type. |
| 3 | Trace the configuration values through the initialization implementation. | The values are actually used in configuring the I2C peripheral; any interface or type mismatch is recorded for investigation. |

**Evidence:** Header/source line references and interface checklist.

**Actual result:** —  
**Status:** Not Run

<a name="tc-008"></a>

### TC-008 — Review shared UART initialization interface

| Field | Details |
|---|---|
| Requirements | `DRV-07` |
| Test conditions | `COND-DRV-07c`, `COND-DRV-07d` |
| Approach | S |
| Priority | P1 |
| Test design technique | Interface review |
| Preconditions | UART source and headers for both compiled ECUs are accessible. |
| Test data / variants | `void UART_init(const UART_ConfigType *Config_Ptr);`; `bit_data`, `parity`, `stop_bit`, `baud_rate` with corresponding UART_BitData, UART_Parity, UART_StopBit, UART_BaudRate types. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Inspect UART_init declarations and definitions used by both ECU builds. | Both use the specified void initialization interface accepting a const UART_ConfigType pointer. |
| 2 | Inspect UART_ConfigType field names and type definitions. | All four specified configuration fields have the specified types; each configuration type uses an appropriate uint8, uint16, uint32 or enumeration type. |
| 3 | Trace each configuration field into peripheral initialization and record the relevant code. | The implementation uses the provided data bits, parity, stop bits and baud rate configuration; any inconsistencies are documented. |

**Evidence:** Header/source references and interface checklist for both ECUs.

**Actual result:** —  
**Status:** Not Run

<a name="tc-009"></a>

### TC-009 — Review Timer1 interfaces, modes and interrupt implementation

| Field | Details |
|---|---|
| Requirements | `DRV-08`, `DRV-09`, `DRV-10`, `DRV-11`, `SYS-03` |
| Test conditions | `COND-DRV-08b`, `COND-DRV-08d`, `COND-DRV-08e`, `COND-DRV-08f`, `COND-DRV-09a`, `COND-DRV-09b`, `COND-DRV-09c`, `COND-DRV-10a`, `COND-DRV-10b`, `COND-DRV-10c`, `COND-DRV-11a`, `COND-DRV-11b`, `COND-DRV-11c`, `COND-DRV-11d`, `COND-SYS-03c` |
| Approach | S |
| Priority | P1 |
| Test design technique | Interface and control-flow review |
| Preconditions | Timer1 driver source/header and both ECU application files are available. |
| Test data / variants | Timer1_ConfigType: initial_value and compare_value (uint16); prescaler (Timer1_Prescaler), mode (Timer1_Mode), latter types uint8 or enum. Required functions: Timer1_init(const Timer1_ConfigType *Config_Ptr), Timer1_deInit(void), Timer1_setCallBack(void (*a_ptr)(void)); all void. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Inspect the Timer1 configuration type, field definitions, and the three function declarations/definitions. | Four fields, allowable types, required parameter signatures and void return types match DRV-08 and DRV-11. |
| 2 | Trace the mode selection and initial/compare register setup in the driver. | Normal and compare modes are selectable through the configuration; compare value is applied in compare mode. Mode bits and configuration paths agree with the ATmega32 technical reference. |
| 3 | Locate interrupt enabling, vector implementations and callback usage in both modes. | Normal-mode and compare-mode ISRs are implemented; Timer1 uses interrupts and has a callback registration/invocation mechanism. |
| 4 | Trace Timer1 initialization and timing callbacks used by the HMI and Control applications. | HMI display timing and Control motor timing are controlled using Timer1, with source references for each; the HMI owns its display timing. |

**Evidence:** Interface checklist, source references for modes/ISRs and application usage. This is static evidence; runtime behavior is verified separately.

**Actual result:** —  
**Status:** Not Run

<a name="tc-010"></a>

### TC-010 — Review buzzer driver interface and implementation

| Field | Details |
|---|---|
| Requirements | `DRV-12` |
| Test conditions | `COND-DRV-12c`, `COND-DRV-12d` |
| Approach | S |
| Priority | P2 |
| Test design technique | Interface and source review |
| Preconditions | Control ECU buzzer driver and GPIO driver headers/source are available. |
| Test data / variants | Required void functions: `Buzzer_init()`, `Buzzer_on(void)`, `Buzzer_off(void)`. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Inspect the buzzer driver declaration and definition of each required function. | All three interfaces exist and have void return types as specified. |
| 2 | Trace initialization, activation and deactivation to GPIO operations and static pin configuration. | The buzzer driver uses the GPIO driver rather than bypassing it. The intended initialization path configures output and deactivates the buzzer. |

**Evidence:** Source references for driver interfaces and GPIO calls.

**Actual result:** —  
**Status:** Not Run

## 7. Component and Component Integration Testing

Verify individual driver behavior using controlled, separately identified test firmware or harnesses where necessary.

<a name="tc-011"></a>

### TC-011 — Verify GPIO input and output behavior

| Field | Details |
|---|---|
| Requirements | `DRV-01` |
| Test conditions | `COND-DRV-01c`, `COND-DRV-01d` |
| Approach | C |
| Priority | P2 |
| Test design technique | Equivalence partitioning; branch-oriented component test |
| Preconditions | Separate GPIO harness for the HMI and Control ECU targets; available simulation pins identified and isolated from other driven outputs. |
| Test data / variants | Variants: both ECU builds. Logic LOW (0) and HIGH (1); representative pin and port functions exposed by the driver. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Build and load the isolated harness for each ECU. Configure a representative unused pin as output using the GPIO driver; inspect direction and virtual logic signal. | The selected pin is configured as an output without incorrectly altering other configured pins. |
| 2 | Write LOW, then HIGH, then LOW to the selected output through the driver. Observe the signal. | The output follows each written value. |
| 3 | Configure an isolated pin as input; apply simulated LOW and HIGH externally, and read it through the GPIO API. | The pin is configured as input. The returned value follows the external input, rather than the output latch. |
| 4 | For exposed port-wide APIs, repeat with a safe group of isolated pins and the patterns 0x55 and 0xAA, making sure the entire tested port is available. | The read/write results match the applied patterns and requested direction. If a port-wide operation cannot be safely isolated, record that limitation rather than inferring a pass. |

**Evidence:** Harness source/build identity, register observations and pin/port logic traces for both variants.

**Actual result:** —  
**Status:** Not Run

<a name="tc-012"></a>

### TC-012 — Verify LCD driver in the selected data mode

| Field | Details |
|---|---|
| Requirements | `SYS-03`, `DRV-02` |
| Test conditions | `COND-SYS-03b`, `COND-DRV-02c`, `COND-DRV-02e` |
| Approach | C, I |
| Priority | P2 |
| Test design technique | Equivalence partitioning; boundary-length display check |
| Preconditions | HMI LCD harness, configured 2×16 LCD and the selected data mode recorded in TC-003. |
| Test data / variants | Row 1: `0123456789ABCDEF`; row 2: `****************` (16 characters each); short text `MENU`. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Initialize the LCD through its driver using the selected 4-bit or 8-bit mode. | Display initializes and accepts commands in the configured mode. |
| 2 | Write the 16-character text to the first row and the asterisk pattern to the second row using the driver APIs. | Both complete rows are displayed correctly, without misplaced, missing or corrupted characters. |
| 3 | Clear or replace the displayed content with the short text using the available driver operations. | The intended short text is readable at the selected location and the requested clear/replacement operation behaves correctly. |

**Evidence:** LCD screenshots, harness configuration and selected data mode.

**Actual result:** —  
**Status:** Not Run

<a name="tc-013"></a>

### TC-013 — Verify keypad detection and key mapping

| Field | Details |
|---|---|
| Requirements | `SYS-03`, `DRV-03` |
| Test conditions | `COND-SYS-03a`, `COND-DRV-03c` |
| Approach | C, I |
| Priority | P2 |
| Test design technique | Equivalence partitioning; systematic key mapping |
| Preconditions | HMI keypad harness displaying or logging the raw decoded key; 4×4 keypad connected and its configured mapping recorded. |
| Test data / variants | All 16 physical key positions, one at a time; expected symbol from the documented/configured layout. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Prepare a 4×4 worksheet of physical row/column positions and expected labels based on the project configuration. | Every physical key position has an expected decoded symbol. |
| 2 | Press and release each key individually. Record the decoded symbol before moving to the next key. | Each of the 16 key positions is detected and returns its mapped symbol, with no incorrect mapping or missed individual key. |
| 3 | Compare the actual and expected 4×4 mapping; retain the result for every position. | All 16 positions match the configured layout. Any difference is identifiable by physical key position. |

**Evidence:** Expected/actual key-position mapping and decoded key log or screenshots.

**Actual result:** —  
**Status:** Not Run

<a name="tc-014"></a>

### TC-014 — Verify motor rotation direction and stop

| Field | Details |
|---|---|
| Requirements | `DRV-04` |
| Test conditions | `COND-DRV-04d`, `COND-DRV-04e`, `COND-DRV-04f` |
| Approach | C, I |
| Priority | P1 |
| Test design technique | State transition testing |
| Preconditions | Isolated Control ECU motor-driver harness, motor/L293D connected; use a supported nonzero command that makes direction observable. |
| Test data / variants | Sequence: stopped → CW → stopped → CCW → stopped; use 50% demonstration command when appropriate for visibility. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Invoke motor initialization and the stop command according to the driver API. | The motor is stationary and drive signals represent the stopped state. |
| 2 | Command clockwise rotation and observe the model and direction signals; then issue stop. | Motor rotates clockwise while commanded and becomes stationary after stop. |
| 3 | Command anticlockwise rotation, then issue stop again. | Motor rotates anticlockwise while commanded and becomes stationary after stop. |

**Evidence:** Direction-signal trace, motor observation and harness commands; note any simulation visibility limitation.

**Actual result:** —  
**Status:** Not Run

<a name="tc-015"></a>

### TC-015 — Verify Timer0 PWM control across representative commands

| Field | Details |
|---|---|
| Requirements | `DRV-04` |
| Test conditions | `COND-DRV-04g` |
| Approach | C, I |
| Priority | P1 |
| Test design technique | Boundary value analysis; equivalence partitioning |
| Preconditions | Separate approved motor/PWM harness; virtual oscilloscope on the L293D enable signal. Record the driver's supported speed-command representation. |
| Test data / variants | TD-13: 0%, 50%, 100% commanded PWM (or corresponding API values). |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Initialize PWM/motor control. Issue the 0% command and measure the stable enable signal. | Effective duty cycle is 0% (inactive enable, after transients). |
| 2 | Issue 50%; measure high time and period over several stable PWM cycles and calculate high time ÷ period × 100. | The signal changes to the 50% commanded duty cycle, consistent with timer quantization and instrument resolution. Record measured duty cycle and resolution. |
| 3 | Issue 100%; observe the stable effective enable signal. | The enable is continuously active at the maximum commanded duty cycle after transients. The 100% command is distinguishable from the 50% setting. |
| 4 | Return to 0% and stop the motor. | The signal returns to inactive and the motor is stopped. This component test alone does not establish DRV-04 compliance during the system rotation phases. |

**Evidence:** Oscilloscope captures, on-time/period/duty values and measurement resolution for each command.

**Actual result:** —  
**Status:** Not Run

<a name="tc-016"></a>

### TC-016 — Verify external EEPROM read/write and integrity over I2C

| Field | Details |
|---|---|
| Requirements | `DRV-05`, `DRV-06` |
| Test conditions | `COND-DRV-05c`, `COND-DRV-05d`, `COND-DRV-05e`, `COND-DRV-05f`, `COND-DRV-06f` |
| Approach | C, I |
| Priority | P1 |
| Test design technique | Equivalence partitioning; data integrity check |
| Preconditions | Disposable Proteus EEPROM image; separate Control ECU EEPROM/I2C harness; choose two distinct valid test addresses from the device map outside the password storage region and record them. No live credential data used. |
| Test data / variants | Hex bytes 0x00, 0xFF, 0x55, 0xAA; two distinct recorded addresses A and B. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Initialize I2C and EEPROM through the driver. Observe the bus for normal addressed transactions. | The Control ECU establishes normal I2C communication with the external EEPROM. |
| 2 | Write 0x55 to address A and 0xAA to address B using the EEPROM API. Wait for completion according to the device/driver write-cycle behavior; read both addresses using the EEPROM API. | Each location returns the byte written to it; writing one location does not alter the other. |
| 3 | Write 0x00 and then 0xFF at address A, allowing normal completion and reading after each write. Read B again. | Each new value at A is returned exactly; B retains 0xAA. Stored and retrieved data are consistent. |
| 4 | Restore or discard the disposable EEPROM image and record the result. | The original EEPROM/firmware baseline is untouched. |

**Evidence:** Recorded addresses, expected/actual byte log and I2C trace or simulation debugger evidence.

**Actual result:** —  
**Status:** Not Run

<a name="tc-017"></a>

### TC-017 — Verify I2C configuration parameter application

| Field | Details |
|---|---|
| Requirements | `DRV-06` |
| Test conditions | `COND-DRV-06e` |
| Approach | C |
| Priority | P2 |
| Test design technique | Configuration-based review; equivalence partitioning |
| Preconditions | Isolated Control ECU I2C harness, MCU clock 8 MHz, approved interface and ATmega32 technical reference; logic analyzer/virtual scope or register debugger. |
| Test data / variants | Use the project TWI_ConfigType values, then a distinct valid address/bit-rate configuration supported by the driver; record exact numeric settings before execution. Do not confuse the MCU own-address setting with the EEPROM device address. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Initialize the driver with the recorded project configuration; inspect the effective address and bit-rate settings in the relevant peripheral registers. | Register configuration corresponds to the supplied address and bit-rate parameters according to the device reference. |
| 2 | Perform a normal transaction using a valid addressed peer and capture the I2C clock where available. | Observed clock and communication are consistent with the supplied bit-rate setting, prescaler, 8 MHz clock and measurement resolution. |
| 3 | Reinitialize with the second valid configuration; inspect the register settings and clock again where a compatible peer is available. | Changed valid parameters are applied, rather than silently retaining fixed values. Record the expected and observed configuration for each setting. |

**Evidence:** Configuration values, register readouts and clock trace/measurement; report unavailable observation rather than assuming it.

**Actual result:** —  
**Status:** Not Run

<a name="tc-018"></a>

### TC-018 — Verify UART configuration and bidirectional data integrity

| Field | Details |
|---|---|
| Requirements | `DRV-07` |
| Test conditions | `COND-DRV-07e`, `COND-DRV-07f`, `COND-DRV-07g` |
| Approach | C, I |
| Priority | P1 |
| Test design technique | Equivalence partitioning; configuration combinations |
| Preconditions | Both isolated ECU harnesses, UART wiring, 8 MHz clocks, and communication observer/debugger; matching compatible UART configurations on both ends. |
| Test data / variants | Project configuration (record bit_data, parity, stop_bit and baud_rate from source); one additional valid supported profile that changes configurable framing/rate as applicable. For an 8-bit profile use bytes 0x00, 0x55, 0xAA, 0xFF and ASCII `12345`; for another data width use representable values. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Initialize both ECUs using the recorded matching project profile. Inspect the effective frame settings and baud-rate configuration on each MCU. | Data bits, parity, stop bits and baud rate correspond to the supplied configuration on both ends. Measured serial bit timing is consistent with configured baud rate, clock and instrument resolution. |
| 2 | Send the recorded payload from HMI to Control and capture the transmitted and received values. | The receiver obtains the exact payload in the correct order and framing. |
| 3 | Repeat the transmission from Control to HMI. | The opposite direction also delivers the exact payload in order. |
| 4 | Repeat register and transfer checks using the additional supported compatible profile, with recorded exact data values. | The selected configurable frame/rate values are applied; the data remain intact in both directions. |

**Evidence:** Configuration and register record, UART bit timing/framing trace, TX/RX payload comparison for each direction/profile.

**Actual result:** —  
**Status:** Not Run

<a name="tc-019"></a>

### TC-019 — Verify Timer1 normal mode and overflow callback

| Field | Details |
|---|---|
| Requirements | `DRV-08`, `DRV-09`, `DRV-10`, `DRV-11` |
| Test conditions | `COND-DRV-08c`, `COND-DRV-09a`, `COND-DRV-09b`, `COND-DRV-09d`, `COND-DRV-09e`, `COND-DRV-10a`, `COND-DRV-10c`, `COND-DRV-10d`, `COND-DRV-11e`, `COND-DRV-11g` |
| Approach | C |
| Priority | P1 |
| Test design technique | State transition testing; branch-oriented component test |
| Preconditions | Isolated Timer1 harness for each ECU build, 8 MHz MCU clock; callback increments a volatile diagnostic counter or toggles an isolated output. Initial counter zero. Record supported configuration enum values. |
| Test data / variants | Normal mode, prescaler 64, initial_value 53036, compare_value 12499 (not used as a compare operation in normal mode). Expected first overflow: (65536 − 53036) × 64 ÷ 8,000,000 = 0.100 s nominal. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Register the diagnostic callback with Timer1_setCallBack; initialize Timer1 with the recorded normal-mode configuration. Inspect the counter preload, prescaler and mode/interrupt bits. | Initialization uses the selected normal mode, initial value and prescaler; overflow interrupt is enabled and normal-mode vector is used. |
| 2 | Observe callback counter/signal from timer start to first overflow; record the simulation time and counter value. | The first overflow occurs after the configured count (nominally 0.100 s, allowing timer tick and instrument resolution for this driver check). The registered callback runs at the overflow, not a compare match. |
| 3 | Repeat independently in the other ECU harness. | Both compiled driver implementations exhibit the required normal-mode behavior. Any unobservable interrupt/callback is recorded as a limitation. |

**Evidence:** Config/register snapshot, callback trace and calculated/observed first-overflow timing for both builds. Do not assume later overflows have the same interval unless the harness reloads the counter.

**Actual result:** —  
**Status:** Not Run

<a name="tc-020"></a>

### TC-020 — Verify Timer1 compare mode and compare callback

| Field | Details |
|---|---|
| Requirements | `DRV-08`, `DRV-09`, `DRV-10`, `DRV-11` |
| Test conditions | `COND-DRV-08c`, `COND-DRV-08d`, `COND-DRV-09a`, `COND-DRV-09c`, `COND-DRV-09d`, `COND-DRV-09e`, `COND-DRV-10b`, `COND-DRV-10c`, `COND-DRV-10d`, `COND-DRV-11e`, `COND-DRV-11g` |
| Approach | C |
| Priority | P1 |
| Test design technique | State transition testing; branch-oriented component test |
| Preconditions | Isolated Timer1 harness for each ECU build, 8 MHz clock; volatile diagnostic counter or observable output; callback registered before enabling timer. |
| Test data / variants | Compare mode, prescaler 64, initial_value 0, compare_value 12499. For CTC operation expected compare period: (12499 + 1) × 64 ÷ 8,000,000 = 0.100 s nominal. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Initialize Timer1 with the recorded compare-mode configuration and inspect the relevant mode, initial value, compare register, prescaler and compare interrupt configuration. | The requested compare mode is selected, the configured compare value is applied, and the compare interrupt is enabled. |
| 2 | Observe at least two compare events and the registered callback output/counter. Measure the interval between events. | Callback is invoked by compare events; observed interval and counter behavior agree with the selected compare configuration, timer tick and simulation measurement resolution. |
| 3 | Repeat with another valid compare value (e.g. 6249, nominal 0.050 s for CTC), then repeat the check on the other ECU harness. | The selected compare value changes the event interval as expected; both builds support configured compare mode and callback operation. |

**Evidence:** Configuration and register inspection; compare interrupt/callback traces and calculated/observed intervals for both builds.

**Actual result:** —  
**Status:** Not Run

<a name="tc-021"></a>

### TC-021 — Verify Timer1 deinitialization

| Field | Details |
|---|---|
| Requirements | `DRV-11` |
| Test conditions | `COND-DRV-11f` |
| Approach | C |
| Priority | P2 |
| Test design technique | State transition testing |
| Preconditions | Isolated Timer1 harness for each ECU build; successful initialization and observable callbacks available for the mode being tested. |
| Test data / variants | Variants: normal and compare modes using TC-019/TC-020 configurations; deinitialize after an observed event, away from the next expected event. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Initialize and register the diagnostic callback for the selected mode. Observe at least one expected event. For normal mode, use a reloaded preload or record the next expected overflow. | The timer is demonstrably running before deinitialization. |
| 2 | Call Timer1_deInit(void) and inspect timer clock state and relevant interrupt enable state. | Timer1 is disabled; it no longer counts or generates Timer1 callbacks. |
| 3 | Observe for longer than two expected event intervals for the selected configuration, accounting for any normal-mode preload policy. Record the callback count before and after. | The counter/Timer1 callback observations confirm no further Timer1 events after deinitialization. |
| 4 | Repeat for both modes and both ECU builds, using fresh harness initial states. | The required disable behavior is demonstrated in each applicable variant. |

**Evidence:** Mode-specific before/after register and callback trace; harness version and observation interval.

**Actual result:** —  
**Status:** Not Run

<a name="tc-022"></a>

### TC-022 — Verify buzzer initialization, activation and deactivation

| Field | Details |
|---|---|
| Requirements | `DRV-12` |
| Test conditions | `COND-DRV-12e`, `COND-DRV-12f`, `COND-DRV-12g` |
| Approach | C, I |
| Priority | P2 |
| Test design technique | State transition testing |
| Preconditions | Isolated Control ECU buzzer harness with configured pin connected to simulated buzzer; virtual probe available. |
| Test data / variants | Sequence: Buzzer_init() → Buzzer_on() → Buzzer_off(). |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Call Buzzer_init() and inspect the configured pin direction and buzzer signal. | The pin is configured as an output and the buzzer is inactive. |
| 2 | Call Buzzer_on() and observe the signal/buzzer state. | The buzzer is active. |
| 3 | Call Buzzer_off() and observe again. | The buzzer is inactive. |

**Evidence:** Pin direction/register observation and buzzer control signal trace.

**Actual result:** —  
**Status:** Not Run

## 8. Functional and Integrated System Testing

Verify complete system behavior against the approved functional requirements, using simulation and appropriate non-modifying observations.

<a name="tc-023"></a>

### TC-023 — Create and confirm a valid five-digit password

| Field | Details |
|---|---|
| Requirements | `FR-01`, `FR-02`, `FR-03`, `FR-04`, `FR-06`, `FR-19`, `SYS-03` |
| Test conditions | `COND-FR-01a`, `COND-FR-01b`, `COND-FR-01c`, `COND-FR-02a`, `COND-FR-02b`, `COND-FR-02c`, `COND-FR-03a`, `COND-FR-03b`, `COND-FR-04a`, `COND-FR-04d`, `COND-FR-06a`, `COND-FR-06b`, `COND-FR-19a`, `COND-SYS-03a`, `COND-SYS-03b` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | Equivalence partitioning; state transition testing |
| Preconditions | F0: no valid initialized password; baseline firmware running in Proteus. |
| Test data / variants | TD-01 = 12345; confirmation = 12345; designated confirmation key [Enter]. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Start both ECUs with F0 and observe the LCD. | The system requests creation of a five-digit password (not authentication against an existing password). |
| 2 | Type `1`, `2`, `3`, `4`, `5` one at a time, observing the LCD after each key. Pause before pressing [Enter]. | Exactly one asterisk appears per digit; actual digits are not displayed. The five-digit entry does not complete the creation submission before the designated confirmation input. |
| 3 | Press [Enter] and observe the next screen. | The first entry is submitted and the LCD requests password confirmation. |
| 4 | Type `12345` again one digit at a time and observe the display, then press [Enter]. | One asterisk appears for each confirmation digit; actual digits are masked. The two matching entries are accepted. |
| 5 | Observe the resulting screen. | The system proceeds to the main menu, containing recognisable Open Door (+) and Change Password (-) options. |

**Evidence:** LCD screenshots or recording at creation, masked entry, confirmation and main menu; record the exact confirmation key. EEPROM commit is independently covered by TC-024.

**Actual result:** —  
**Status:** Not Run

<a name="tc-024"></a>

### TC-024 — Verify UART password submission and confirmed EEPROM storage

| Field | Details |
|---|---|
| Requirements | `FR-03`, `FR-04`, `SYS-04` |
| Test conditions | `COND-FR-03a`, `COND-FR-03b`, `COND-FR-03c`, `COND-FR-03d`, `COND-FR-04a`, `COND-FR-04b`, `COND-FR-04c`, `COND-SYS-04b` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | Decision table testing; data integrity check |
| Preconditions | F0; read-only observation of UART and EEPROM password region available (e.g. virtual serial trace/debugger). Identify the password storage location from source; record initial contents. |
| Test data / variants | TD-01 = 12345; matching confirmation = 12345. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Record the EEPROM password region and start capturing UART. Enter the five-digit password; pause before [Enter] and record observed traffic and EEPROM contents. | Before a matching password pair is confirmed, the saved-password data in EEPROM remain uninitialized; the first candidate must not be stored as the password. Raw protocol traffic may occur; it does not by itself constitute a completed submission. |
| 2 | Press [Enter] to submit the first entry. Inspect the transmitted password entry and the Control ECU's received values. | The complete submitted entry corresponds to the five digits entered; UART transfers the data to the Control ECU without corruption. The unconfirmed entry is not written as the saved password in EEPROM. |
| 3 | Enter the same five digits as confirmation. Check EEPROM before pressing [Enter]; then submit and inspect received values, comparison outcome and storage after completion. | The second submitted entry corresponds to the same five digits. The Control ECU compares the entries and stores the password only after they match; the EEPROM representation corresponds to `12345` according to the actual driver/application format. |
| 4 | Observe the main menu; retain trace of ordering. | The menu is reached only following successful initialization. Record UART and EEPROM evidence of the successful commit. |

**Evidence:** Timestamped UART TX/RX observations and read-only EEPROM snapshots before first entry, before confirmation and after matching confirmation; LCD/menu evidence.

**Actual result:** —  
**Status:** Not Run

<a name="tc-025"></a>

### TC-025 — Reject incomplete password credentials

| Field | Details |
|---|---|
| Requirements | `FR-01`, `FR-03`, `FR-04` |
| Test conditions | `COND-FR-01d`, `COND-FR-03b`, `COND-FR-04c` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | Boundary value analysis; equivalence partitioning |
| Preconditions | Independent F0 setup for each variant. For confirmation variants, submit valid first entry `12345` and stop at the confirmation prompt. Use read-only storage observation where needed to verify no committed credential. |
| Test data / variants | TD-11 (0 digits), TD-08 (`1234`, 4 digits); variants: both lengths at creation and at confirmation (four runs). |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Reach the designated entry screen; enter the variant's digits, if any, and press [Enter]. | A zero- or four-digit entry is not accepted as a valid five-digit credential or matching confirmation. |
| 2 | Observe the screen and authentication/initialization state; check for unintended valid credential storage. | The system does not authorize a completed initialization based on the incomplete entry. It may ignore or reject the premature confirmation or request a retry; no short password is committed. |
| 3 | Following the actual permitted retry/entry mechanism, complete a valid matching five-digit creation and confirmation, if the system remains operable. | A valid five-digit credential can be established. Record any blocked or unresponsive flow separately; a short entry is not treated as a successful valid password. |

**Evidence:** Per-variant input log, screen sequence and storage observation where needed. Record exact behavior; do not impose an unspecified error-message format.

**Actual result:** —  
**Status:** Not Run

<a name="tc-026"></a>

### TC-026 — Handle additional digits beyond the five-digit boundary

| Field | Details |
|---|---|
| Requirements | `FR-01` |
| Test conditions | `COND-FR-01e` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | Boundary value analysis |
| Preconditions | Fresh F0 for each variant; for confirmation variant submit first entry `12345`. Observe submitted data/EEPROM when necessary. |
| Test data / variants | TD-09 = `123456` (6 digits); run once at creation and once at confirmation. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Enter six numeric keys in sequence at the designated entry screen and observe input handling before [Enter]. | The system does not treat the input as a six-digit valid password. The sixth key may be ignored or the invalid entry may be rejected. |
| 2 | Submit using [Enter]. If only five digits were retained, record the accepted five-digit value and complete the matching valid confirmation where applicable. If rejected, follow the available retry flow with a valid five-digit entry. | Only a matching valid five-digit credential can complete initialization; a six-digit credential is never committed. |
| 3 | Inspect the submitted/stored credential representation if creation succeeds and record the actual outcome. | A successful stored credential contains exactly five numeric digits, corresponding to the accepted matching entries. No extra digit becomes part of the valid credential. |

**Evidence:** Entry screen/trace and submitted/stored data evidence for both variants; record the implementation-dependent handling.

**Actual result:** —  
**Status:** Not Run

<a name="tc-027"></a>

### TC-027 — Handle non-numeric keys in password entry

| Field | Details |
|---|---|
| Requirements | `FR-01` |
| Test conditions | `COND-FR-01f` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | Equivalence partitioning |
| Preconditions | Fresh F0 for each variant; use both creation and confirmation screens (first entry `12345` for confirmation variants). Record non-numeric labels supported by configured keypad. |
| Test data / variants | TD-10: press `+`, `-` and other configured non-confirmation operator keys, one at a time between `12` and `345`. The designated [Enter] key is tested separately. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | At the entry screen type `12`, press one selected non-numeric key, then type `345` where the input flow permits. | The non-numeric key is neither counted nor translated into a password digit. It may be ignored or cause rejection/re-entry; if retained, the numeric entry corresponds to `12345` only. |
| 2 | Press [Enter] if the entry screen permits and complete the matching confirmation if a valid five-digit entry was retained. Otherwise re-enter a valid password through the available retry flow. | Only a matching five-numeric-digit credential can initialize the system. No non-numeric character is stored as part of a valid password. |
| 3 | Repeat independently for each applicable operator and both entry screens; record actual handling. | Each non-numeric variant satisfies the numeric password constraint; any invalid acceptance is flagged. |

**Evidence:** Key/input log, LCD and submitted/EEPROM data as applicable; separate results per key and screen.

**Actual result:** —  
**Status:** Not Run

<a name="tc-028"></a>

### TC-028 — Accept valid numeric password partitions and leading zeros

| Field | Details |
|---|---|
| Requirements | `FR-01` |
| Test conditions | `COND-FR-01c`, `COND-FR-01g` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | Equivalence partitioning; representative boundary patterns |
| Preconditions | Independent F0 for each variant; usable setup flow. |
| Test data / variants | TD-05 = `01234`; TD-06 = `00000`; TD-07 = `99999`; additional synthetic pattern `56789` (together these exercise digits 0–9). |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Create and confirm the same five-digit variant using [Enter] for each entry. | The matching five-digit numeric password is accepted and the main menu is displayed. Leading zeros are not rejected solely because the value begins with zero. |
| 2 | Select Open Door (+); enter the exact same five-digit variant and submit. Observe the authorization outcome. | The system accepts the entered credential and allows door operation; the complete five-digit sequence, including leading zeros, is preserved. |
| 3 | Allow the operation to finish and restore F0 for the next variant. | Results are recorded independently for all four valid patterns. |

**Evidence:** Masked entry/menu and subsequent successful authentication evidence for each variant; read-only EEPROM observation if needed to confirm exact representation.

**Actual result:** —  
**Status:** Not Run

<a name="tc-029"></a>

### TC-029 — Repeat creation after mismatching confirmations

| Field | Details |
|---|---|
| Requirements | `FR-04`, `FR-05` |
| Test conditions | `COND-FR-04c`, `COND-FR-05a`, `COND-FR-05b`, `COND-FR-05c`, `COND-FR-05d` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | Decision table testing; state transition testing; error guessing |
| Preconditions | F0 and read-only EEPROM observation of the password region; no prior valid password. |
| Test data / variants | TD-01 = 12345; TD-04 = 11111; final matching confirmation 12345. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Enter `12345` and submit. Confirm with `11111` and submit. | The mismatch is detected; the system returns to password creation. It does not proceed to the main menu or store an unconfirmed/mismatched candidate as the saved password in EEPROM. |
| 2 | Inspect the password region and repeat the mismatching creation/confirmation sequence three more times (four consecutive mismatches total). | After each mismatch, creation is requested again; the saved-password data remain uninitialized, and no mismatching password is stored as the saved credential. The authentication-attempt lockout is not applied to creation mismatch; repeated mismatches do not end the creation flow. |
| 3 | Create `12345` and confirm `12345` using [Enter]. | The matching pair is accepted after the previous mismatches; the confirmed password is stored and the main menu is displayed. |

**Evidence:** Recording of each mismatch/retry and matching completion; EEPROM observations after mismatches and final success.

**Actual result:** —  
**Status:** Not Run

<a name="tc-030"></a>

### TC-030 — Verify main menu options and unrelated key handling

| Field | Details |
|---|---|
| Requirements | `FR-06` |
| Test conditions | `COND-FR-06a`, `COND-FR-06b`, `COND-FR-06c`, `COND-FR-06d` |
| Approach | E2E |
| Priority | P2 |
| Test design technique | State transition testing; equivalence partitioning |
| Preconditions | F1: valid password `12345` stored and main menu displayed. Restore F1 independently for selection variants. |
| Test data / variants | Menu keys `+`, `-`; all other configured keypad labels (digits, operators and [Enter] other than +/−). |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Observe the main menu and record the displayed options. | Open Door (+) and Change Password (-) are recognisable and readable. |
| 2 | Press each unrelated key individually while the system awaits selection. Observe the screen, motor, buzzer and operation state. | No unrelated key selects either operation or authorizes a motor/alarm action; the menu remains available for valid selection. Any permissible feedback is recorded. |
| 3 | From F1, press `+`. Observe the next state. | The system selects Open Door and requests the current password. |
| 4 | Restore F1 and press `-`. Observe the next state. | The system selects Change Password and requests the existing password. |

**Evidence:** Menu screenshot, unrelated-key observation log and next-state evidence for each valid selection.

**Actual result:** —  
**Status:** Not Run

<a name="tc-031"></a>

### TC-031 — Authorize door operation using the stored password

| Field | Details |
|---|---|
| Requirements | `FR-07`, `SYS-04` |
| Test conditions | `COND-FR-07a`, `COND-FR-07b`, `COND-FR-07c`, `COND-FR-07d`, `COND-SYS-04a`, `COND-SYS-04c` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | Decision table testing; state transition testing |
| Preconditions | F1; UART observer and read-only EEPROM/Control application observation available; motor initially stopped. |
| Test data / variants | TD-01 = `12345`; `+`; [Enter]. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Select Open Door (+). Observe LCD and motor state before entering the password. | The current password is requested; no door movement is authorized before successful authentication. |
| 2 | Enter `12345` and submit. Capture the password entry sent via UART and the value received by the Control ECU. | The submitted password is transferred intact through UART. |
| 3 | Observe the Control ECU retrieval/comparison of the stored password using non-modifying observation; correlate it with motor authorization. | The Control ECU retrieves the saved password from EEPROM, compares the submitted password with it, accepts the correct match, and authorizes the door operation only after successful authentication. |
| 4 | Allow the operation to complete before ending the test. | The authorized motor operation occurs. Detailed direction/duration and message criteria are evaluated in TC-032. |

**Evidence:** UART trace, read-only EEPROM/comparison evidence and timestamped motor authorization observation.

**Actual result:** —  
**Status:** Not Run

<a name="tc-032"></a>

### TC-032 — Verify door cycle direction, phase durations and LCD synchronization

| Field | Details |
|---|---|
| Requirements | `FR-08`, `FR-09`, `FR-10`, `FR-11`, `SYS-03`, `SYS-04`, `DRV-08` |
| Test conditions | `COND-FR-08a`, `COND-FR-08b`, `COND-FR-09a`, `COND-FR-09b`, `COND-FR-10a`, `COND-FR-10b`, `COND-FR-10c`, `COND-FR-11a`, `COND-FR-11b`, `COND-FR-11c`, `COND-FR-11d`, `COND-SYS-03c`, `COND-SYS-04c`, `COND-DRV-08e`, `COND-DRV-08f` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | State transition testing; timing verification |
| Preconditions | F1; use baseline firmware or identified approved demonstration configuration with observable motor direction; virtual probes on direction/enable signals and simulation-time reference. Record firmware and PWM setting. |
| Test data / variants | TD-01 = `12345`; timing acceptance: CW 14.5–15.5 s; hold 2.5–3.5 s; CCW 14.5–15.5 s, inclusive. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Select `+`, enter and submit the current valid password. Record the start of motor rotation and the displayed unlocking message. | Following successful authentication the motor rotates clockwise. A meaningful, readable unlocking message is displayed during that phase and fits the 2×16 LCD. |
| 2 | Record the end of clockwise rotation and calculate the duration using simulation time. | Clockwise rotation lasts 14.5–15.5 s (inclusive). |
| 3 | Record the stationary interval from the end of clockwise rotation to the start of the opposite rotation. | The motor remains stationary for 2.5–3.5 s (inclusive). |
| 4 | Observe the next direction, locking message and time from start to end of anticlockwise rotation. | Motor rotates anticlockwise for 14.5–15.5 s (inclusive), with a meaningful readable locking message during the associated operation. |
| 5 | Observe motor state after the locking phase and compare message and motor timestamps. | Motor stops after locking. The appropriate status message is displayed during each associated motor phase, without a misleading state indication; record message onset/end and any discrepancy relative to the motor operation and measurement resolution. Record measured durations for each phase individually. |

**Evidence:** Simulation-time signal traces, LCD recording/screenshots and observed direction; record phase start/end/duration and measurement resolution. Do not infer physical door position or actual RPM.

**Actual result:** —  
**Status:** Not Run

<a name="tc-033"></a>

### TC-033 — Verify 100% commanded PWM during both rotation phases

| Field | Details |
|---|---|
| Requirements | `DRV-04` |
| Test conditions | `COND-DRV-04h` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | Boundary value analysis; state transition testing |
| Preconditions | Separately approved and identified verification firmware configuration commanding 100% PWM on rotation; matching rebuilt ECU binaries, F1, and virtual probe on the motor driver enable signal. Do not alter the baseline without approval. |
| Test data / variants | TD-13 = 100% commanded PWM; TD-01 = 12345. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Record the verification firmware revision/build/configuration; select `+` and authenticate with `12345`. | The door operation begins under the independently identified 100% configuration. |
| 2 | Observe stable enable signal and configured duty command during clockwise and anticlockwise rotation; record both. | During each required rotation phase, the motor is commanded at 100% duty cycle and the effective enable signal is continuously active after switching transients. |
| 3 | Record the original 50% baseline configuration separately and compare with DRV-04. | The 50% baseline/demo is recorded as a deviation, not a passing result. If the separately approved 100% configuration is unavailable, this verification case is Blocked at execution; do not create or substitute it without approval. |

**Evidence:** Firmware configuration record, virtual scope capture for both directions and documented 50% baseline deviation. No physical RPM measurement required.

**Actual result:** —  
**Status:** Not Run

<a name="tc-034"></a>

### TC-034 — Change password after valid existing-password authentication

| Field | Details |
|---|---|
| Requirements | `FR-12`, `FR-13` |
| Test conditions | `COND-FR-12a`, `COND-FR-12b`, `COND-FR-13a`, `COND-FR-13b`, `COND-FR-13c` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | Decision table testing; state transition testing |
| Preconditions | F1 with stored `12345`; UART and read-only EEPROM observation available when verifying submission/storage. |
| Test data / variants | TD-01 = 12345; TD-03 = 67890; matching confirmation 67890. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Select Change Password (-) and observe the LCD before entering a credential. | The system requests the existing password; the modification flow is not available before authentication. |
| 2 | Enter `12345`, press [Enter] and observe the next state. | Correct existing-password authentication permits the password creation/confirmation process. |
| 3 | Enter the new five-digit password `67890` one key at a time; observe masking, then submit using [Enter]. Inspect the UART entry. | New entry contains exactly five numeric digits, with one asterisk per digit and no displayed plaintext. The submitted value reaches the Control ECU through UART. |
| 4 | Confirm `67890` in the same way. Observe the EEPROM contents after the matching confirmation. | The confirmation entry is masked and submitted correctly; the Control ECU stores the matching new password. |
| 5 | Observe the resulting screen. | Password modification completes and the main menu is available. Establish F2 only when this valid change succeeds. |

**Evidence:** LCD and UART evidence, EEPROM snapshots and successful change/menu observation.

**Actual result:** —  
**Status:** Not Run

<a name="tc-035"></a>

### TC-035 — Preserve the previous password through mismatching new entries

| Field | Details |
|---|---|
| Requirements | `FR-13`, `FR-04`, `FR-05` |
| Test conditions | `COND-FR-13d`, `COND-FR-13e`, `COND-FR-04c`, `COND-FR-05a`, `COND-FR-05b` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | Decision table testing; state transition testing; error guessing |
| Preconditions | F1 with confirmed `12345`; read-only EEPROM access to password region or equivalent non-modifying storage/transaction evidence. Do not use a cancel operation not specified by the course. |
| Test data / variants | Current = `12345`; proposed new = `67890`; mismatching TD-04 = `11111`; final matching confirmation = `67890`. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Record EEPROM password region; select `-`, authenticate with `12345`, and reach new-password creation. | Existing credential is valid and modification is permitted; EEPROM still contains `12345`. |
| 2 | Enter `67890` and submit. Inspect the password region before confirmation. | The previous password remains intact; the unconfirmed new value has not replaced it. |
| 3 | Confirm with `11111` and submit. Observe the resulting state and inspect EEPROM before entering another password. | Mismatch is detected and creation is repeated. The stored previous password remains `12345`; the mismatching value has not been committed. |
| 4 | Enter and confirm `67890` successfully; inspect EEPROM after the match. | Only after a valid matching confirmation does the stored credential become `67890`, and the menu is reachable. |

**Evidence:** Read-only EEPROM before, during and after modification; screenshots/UART trace showing mismatch and successful retry. If preservation cannot be observed without altering state, record Blocked for that observation, not an inferred pass.

**Actual result:** —  
**Status:** Not Run

<a name="tc-036"></a>

### TC-036 — Apply five-digit numeric entry constraints during password modification

| Field | Details |
|---|---|
| Requirements | `FR-13`, `FR-01` |
| Test conditions | `COND-FR-13a`, `COND-FR-13b`, `COND-FR-13e`, `COND-FR-01d`, `COND-FR-01e`, `COND-FR-01f` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | Boundary value analysis; equivalence partitioning; state transition testing |
| Preconditions | Independent F1 per run, with read-only EEPROM observation available; authenticate `12345` through Change Password (-) before testing new entry. For confirmation variants, submit `67890` as the first new entry. |
| Test data / variants | Eight variants: each of empty input, `6789` (4 digits), `678901` (6 digits), and `67+890` (non-confirmation operator) at new-password creation and at its confirmation. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Record the current EEPROM password, authenticate via `-`, and reach the designated new-password entry or confirmation prompt. | The previous confirmed credential `12345` is still stored until a valid new password pair is confirmed. |
| 2 | Apply the selected variant and submit using [Enter] where the entry flow permits; observe the submitted data and resulting state. | Empty and four-digit entries are not accepted as valid credentials. A sixth digit may be ignored or the entry rejected; only a five-digit numeric value may be retained. A non-numeric operator is not counted or translated into a digit; if the entry is retained, it corresponds to `67890` only. |
| 3 | Inspect EEPROM before any successful matching confirmation. If the entry retained five valid digits and confirmation is still pending, complete a matching confirmation. If rejected, follow the available retry flow using a new matching `67890` pair. Where the tested confirmation already succeeded, inspect the committed value directly. | `12345` remains stored until a matching five-digit numeric replacement is successfully confirmed. If the change completes, the resulting password is exactly the accepted five numeric digits, not an invalid credential. |
| 4 | Repeat with the remaining independent variants; record actual handling and final credential state. | New-password creation and confirmation follow the same input restrictions as initial setup. An unavailable storage observation is not assumed to pass. |

**Evidence:** Per-variant entry/confirmation log and read-only EEPROM observations before any successful match and following valid completion.

**Actual result:** —  
**Status:** Not Run

<a name="tc-037"></a>

### TC-037 — Verify old-password invalidation and new-password authorization

| Field | Details |
|---|---|
| Requirements | `FR-13` |
| Test conditions | `COND-FR-13f`, `COND-FR-13g` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | Equivalence partitioning; decision table testing |
| Preconditions | F2: `12345` successfully changed to `67890` using the actual modification flow; independent F2 for each workflow. |
| Test data / variants | Old password `12345`; current password `67890`; variants: Open Door (+) and Change Password (-). |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | For the selected workflow, start at the main menu and enter the previous password `12345`. | Old password is rejected; no door operation or new-password modification is authorized. |
| 2 | At the permitted retry prompt, submit `67890`. | The current password is accepted; the requested operation (door cycle or password creation/confirmation flow) is authorized. |
| 3 | Record the result, complete the operation if needed and restore F2 before the next workflow variant. | Both workflows are verified using the legitimately replaced credential. |

**Evidence:** Evidence of rejection of the old credential and successful authorization with the new one, separately for both workflows.

**Actual result:** —  
**Status:** Not Run

<a name="tc-038"></a>

### TC-038 — Verify successful authentication within the permitted attempts

| Field | Details |
|---|---|
| Requirements | `FR-07`, `FR-12`, `FR-14`, `FR-15` |
| Test conditions | `COND-FR-07e`, `COND-FR-12c`, `COND-FR-14a`, `COND-FR-14b`, `COND-FR-14d`, `COND-FR-14f`, `COND-FR-15a` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | Decision table testing; boundary value analysis |
| Preconditions | Independent F1 for each run; buzzer inactive and motor stopped; start from main menu with attempt count clear through normal completed setup/flow. |
| Test data / variants | TD-01 = `12345`; TD-02 = `54321`; six variants: each workflow (+ and -) with 0, 1 or 2 preceding wrong entries, followed by one correct entry. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Select the assigned operation. If the variant specifies a wrong entry, submit `54321` once per preceding failure and observe each result before the next submission. | Incorrect entries do not authorize the requested operation. On the first and second consecutive failures, another authentication attempt is permitted and the buzzer remains inactive; motor/new-password creation must not be authorized. |
| 2 | Submit `12345` on attempt 1, 2 or 3 according to the variant. | The correct password within the permitted attempts authorizes only the selected operation, with no security lockout or buzzer. |
| 3 | Observe the authorized state: motor operation for Open Door, or new-password creation for Change Password. Complete or safely restore the fixture after recording evidence. | The successful outcome matches the selected operation. Record every variant separately. |

**Evidence:** Attempt-by-attempt input, LCD, motor/authorization and buzzer observations for all six variants.

**Actual result:** —  
**Status:** Not Run

<a name="tc-039"></a>

### TC-039 — Verify third incorrect attempt triggers the 60-second security lockout

| Field | Details |
|---|---|
| Requirements | `FR-14`, `FR-15`, `FR-16`, `SYS-04` |
| Test conditions | `COND-FR-14a`, `COND-FR-14b`, `COND-FR-14c`, `COND-FR-14f`, `COND-FR-15a`, `COND-FR-15b`, `COND-FR-15c`, `COND-FR-16a`, `COND-FR-16b`, `COND-FR-16c`, `COND-SYS-04d` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | Decision table testing; boundary value analysis; timing verification |
| Preconditions | Independent F1 per workflow; virtual buzzer probe and simulation-time reference; LCD observable; no queued keypad inputs. |
| Test data / variants | TD-02 = `54321`; exactly three consecutive incorrect submissions in each Open Door (+) and Change Password (-) run. Approved inclusive durations: buzzer 59–61 s; LCD error 59–61 s. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Select the assigned workflow and submit `54321` once. Observe the result, then repeat a second time. | First and second incorrect attempts are rejected; retry remains available, no requested operation is authorized, buzzer remains inactive and lockout has not started. |
| 2 | Submit `54321` for the third consecutive time. Record the time of buzzer activation and the time the error message becomes visible. | Third consecutive incorrect authentication attempt triggers lockout. Buzzer activates and a meaningful readable error message appears during lockout, fitting the 2×16 LCD. |
| 3 | Observe until buzzer deactivation and error-message removal. Record start and end of each signal/display separately. | Buzzer remains active for 59–61 s and the LCD error message remains displayed for 59–61 s, both inclusive. No motor operation or password modification is authorized during lockout. |
| 4 | Repeat independently for the other workflow. | The three-attempt limit and lockout behavior apply to both authentication workflows. |

**Evidence:** Simulation-time buzzer trace, timestamped LCD recording and separate duration calculations with measurement resolution, including evidence for both workflows.

**Actual result:** —  
**Status:** Not Run

<a name="tc-040"></a>

### TC-040 — Reject keypad input throughout security lockout

| Field | Details |
|---|---|
| Requirements | `FR-17` |
| Test conditions | `COND-FR-17a`, `COND-FR-17b`, `COND-FR-17c` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | State transition testing; error guessing |
| Preconditions | Independent F1 per workflow; ability to initiate lockout through three wrong entries and observe lockout timing, LCD, motor and buzzer. |
| Test data / variants | Variants: trigger lockout from `+` and from `-`. During the active lockout: digits (including `12345`), `+`, `-`, [Enter]. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Select the workflow, submit `54321` three times and verify lockout is active. Mark its start using simulation time. | Buzzer and error state indicate lockout before any test input is applied. |
| 2 | While lockout is confirmed active (e.g. approximately 5 s into lockout), press numeric keys. Later in the active interval, press `+` and `-`, then submit `12345` using [Enter] while lockout is still active. | Numeric input, menu commands and confirmation are not accepted as operations or authorization. No new password entry or motor activity is triggered; the lockout error state remains active. |
| 3 | Let lockout finish without further keypad input. Observe the resulting system state. | Lockout inputs do not trigger delayed/queued door or change-password actions. Normal menu interaction becomes available only after lockout recovery. |
| 4 | Repeat with the other lockout-triggering workflow. | The keypad lockout condition is verified independently for both workflows. |

**Evidence:** Timestamped sequence of keys, observed LCD state and motor/buzzer traces during and after lockout.

**Actual result:** —  
**Status:** Not Run

<a name="tc-041"></a>

### TC-041 — Recover to main menu and accept valid authentication after lockout

| Field | Details |
|---|---|
| Requirements | `FR-18` |
| Test conditions | `COND-FR-18a`, `COND-FR-18b`, `COND-FR-18c`, `COND-FR-18d` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | State transition testing |
| Preconditions | Independent F1 for each variant; initiate a lockout through the normal three-invalid-attempt sequence and use no keypad inputs until recovery. |
| Test data / variants | Current password `12345`; two variants: choose Open Door (+) after a lockout triggered by Open Door; choose Change Password (-) after a lockout triggered by Change Password. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Trigger lockout from the specified workflow by submitting `54321` three consecutive times. | The lockout is active. |
| 2 | Allow the lockout interval to complete; observe buzzer and LCD. | The buzzer deactivates and the system returns to the main menu. |
| 3 | Select the designated operation and submit `12345`. | Keypad interaction is restored and the correct password authorizes the requested operation without another lockout. |
| 4 | Record the authorized state for both variants. | Successful post-lockout authentication is demonstrated for door opening and password modification. |

**Evidence:** Buzzer-off and main-menu evidence after lockout; LCD and authorization evidence for both recovery variants.

**Actual result:** —  
**Status:** Not Run

<a name="tc-042"></a>

### TC-042 — Reset consecutive incorrect-attempt count after successful authentication

| Field | Details |
|---|---|
| Requirements | `FR-14` |
| Test conditions | `COND-FR-14e` |
| Approach | E2E |
| Priority | P1 |
| Test design technique | State transition testing; decision table testing |
| Preconditions | Independent F1 for each variant; successful door operation/change-password flow can complete to the menu; buzzer inactive initially. |
| Test data / variants | Variants: first workflow + or -, second workflow + or - (four combinations). Wrong password `54321`; initial correct `12345`; if first operation changes password, replace it with and confirm `67890`. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Select the first workflow. Submit the wrong password twice, then submit the current correct password. | Two incorrect attempts are permitted; the third submission is correct and authorizes the operation without lockout. |
| 2 | Complete the authorized operation. For Change Password, create/confirm `67890`; otherwise allow the door cycle to finish. Observe the main menu. | The successful operation completes. The current valid password is known (`12345` or `67890`, depending on the first workflow). |
| 3 | Select the second workflow. Submit `54321` twice and observe the second-attempt state. | The counter has reset: the first and second failures of this new sequence do not trigger security lockout. Another attempt remains available. |
| 4 | Submit the current valid password and observe authorization. Repeat with independent fixtures for the remaining workflow combinations. | The correct entry is accepted; lockout is not triggered merely by accumulating failures across separated successful authentications. |

**Evidence:** Attempt-by-attempt log of both sequences, completion of first operation and authorization after second; buzzer observations for every variant.

**Actual result:** —  
**Status:** Not Run

<a name="tc-043"></a>

### TC-043 — Reuse stored password after MCU restart

| Field | Details |
|---|---|
| Requirements | `FR-19` |
| Test conditions | `COND-FR-19b`, `COND-FR-19d`, `COND-FR-19e` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | State transition testing; persistence check |
| Preconditions | F1 established through valid creation (TD-14), both MCUs at main menu; read-only EEPROM observation if available; reset capability that does not clear EEPROM. |
| Test data / variants | Stored valid password `12345`; restart/reset both MCUs while preserving EEPROM contents. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Record saved credential evidence and the main-menu state before restart. | A previously confirmed valid password is established. |
| 2 | Reset both MCUs without erasing or replacing the EEPROM image. Record the reset method and observe startup. | The previously confirmed credential remains available, and startup proceeds directly to the main menu without requesting password creation. |
| 3 | Select `+` and submit `12345`; observe authorization. | Subsequent authentication uses the retained credential and permits door operation. |
| 4 | Compare EEPROM contents before and after restart where available. | The saved password is unchanged; no new password-creation flow is required. |

**Evidence:** Recorded reset mechanism, startup LCD evidence, valid authentication observation and EEPROM comparison where available.

**Actual result:** —  
**Status:** Not Run

<a name="tc-044"></a>

### TC-044 — Reuse stored password after simulated power cycle

| Field | Details |
|---|---|
| Requirements | `FR-19` |
| Test conditions | `COND-FR-19c`, `COND-FR-19d`, `COND-FR-19e` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | State transition testing; persistence check |
| Preconditions | F1 established through valid creation; a simulated power-cycle procedure for both ECUs and the existing nonvolatile EEPROM that preserves stored contents is available and documented. If the available simulator mechanism clears EEPROM or cannot represent the cycle, the case is Blocked at execution. |
| Test data / variants | TD-14 = stored `12345`; simulate power removal and restoration without erasing/replacing EEPROM. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Record the saved password/EEPROM image and main menu before the cycle. | A confirmed valid credential and the pre-cycle state are documented. |
| 2 | Use the documented simulation power-cycle procedure; restore power to the system without intentionally clearing nonvolatile memory. Do not manually re-enter or reseed the password. | The system restarts with the retained valid password and proceeds directly to the main menu, not to password creation. |
| 3 | Select `+` and submit `12345`. Compare retained EEPROM contents where observable. | The password remains valid and authorizes door operation after the power cycle; recorded retained contents correspond to the previously confirmed value. |

**Evidence:** Power-cycle method and simulator capability record, pre/post startup LCD/EEPROM evidence and subsequent authentication. A simple MCU reset alone does not satisfy this case.

**Actual result:** —  
**Status:** Not Run

<a name="tc-045"></a>

### TC-045 — Reuse a successfully modified password after restart

| Field | Details |
|---|---|
| Requirements | `FR-19`, `FR-13` |
| Test conditions | `COND-FR-19d`, `COND-FR-19f`, `COND-FR-13f`, `COND-FR-13g` |
| Approach | I, E2E |
| Priority | P1 |
| Test design technique | State transition testing; equivalence partitioning |
| Preconditions | F2 established through actual successful change from `12345` to `67890`; both MCUs at the main menu; restart capability preserving EEPROM. |
| Test data / variants | Previous password `12345`; current confirmed password `67890`. |

| Step | Test action | Expected result |
|---:|---|---|
| 1 | Record completed password modification and stored current value. Reset both MCUs without erasing EEPROM. | The system returns directly to the main menu with the newer valid password retained. |
| 2 | Select `+` and submit the old password `12345`. | The previous password is rejected without authorizing operation. |
| 3 | At the next permitted attempt submit `67890`. Observe the result and read-only EEPROM evidence if available. | The modified password, not the previous password, remains valid after restart and authorizes operation. |

**Evidence:** Evidence of valid modification, restart, menu, old-password rejection and new-password acceptance.

**Actual result:** —  
**Status:** Not Run

## 9. Test Design Coverage

### 9.1 Coverage by requirement category

| Category | Requirement groups | Identified test conditions | Conditions mapped to test cases |
|---|---:|---:|---:|
| System requirements | 4 | 15 | 15 |
| Functional requirements | 19 | 77 | 77 |
| Software driver requirements | 12 | 70 | 70 |
| **Total** | **35** | **162** | **162** |

All 35 approved requirement groups and all 162 approved condition IDs have been mapped to the test suite. The 100% figure indicates planned test-design traceability only, not executed or passed coverage. Individual cases may cover multiple conditions and some conditions require evidence from multiple cases.

### 9.2 Case distribution

| Test area | Case IDs | Specifications |
|---|---|---:|
| Static verification | TC-001–TC-010 | 10 |
| Component and component integration | TC-011–TC-022 | 12 |
| Functional and integrated system | TC-023–TC-045 | 23 |
| **Total** | | **45** |

| Priority | Planned case specifications |
|---|---:|
| P1 | 34 |
| P2 | 11 |
| P3 | 0 |
| **Total** | **45** |

Parameterized specifications may require multiple independent executions; the table counts unique test case IDs, not execution runs.

### 9.3 Requirement-to-case index

This index lists the cases associated with each requirement group. The exact individual condition IDs are recorded in each detailed case; the separate Requirements Traceability Matrix will record condition-level linkage and subsequent verification status.

| Requirement group | Conditions mapped | Associated test case IDs |
|---|---:|---|
| SYS-01 | 3/3 | [TC-001](#tc-001) |
| SYS-02 | 3/3 | [TC-002](#tc-002) |
| SYS-03 | 4/4 | [TC-002](#tc-002), [TC-003](#tc-003), [TC-009](#tc-009), [TC-012](#tc-012), [TC-013](#tc-013), [TC-023](#tc-023), [TC-032](#tc-032) |
| SYS-04 | 5/5 | [TC-002](#tc-002), [TC-024](#tc-024), [TC-031](#tc-031), [TC-032](#tc-032), [TC-039](#tc-039) |
| FR-01 | 7/7 | [TC-023](#tc-023), [TC-025](#tc-025), [TC-026](#tc-026), [TC-027](#tc-027), [TC-028](#tc-028), [TC-036](#tc-036) |
| FR-02 | 3/3 | [TC-023](#tc-023) |
| FR-03 | 4/4 | [TC-023](#tc-023), [TC-024](#tc-024), [TC-025](#tc-025) |
| FR-04 | 4/4 | [TC-023](#tc-023), [TC-024](#tc-024), [TC-025](#tc-025), [TC-029](#tc-029), [TC-035](#tc-035) |
| FR-05 | 4/4 | [TC-029](#tc-029), [TC-035](#tc-035) |
| FR-06 | 4/4 | [TC-023](#tc-023), [TC-030](#tc-030) |
| FR-07 | 5/5 | [TC-031](#tc-031), [TC-038](#tc-038) |
| FR-08 | 2/2 | [TC-032](#tc-032) |
| FR-09 | 2/2 | [TC-032](#tc-032) |
| FR-10 | 3/3 | [TC-032](#tc-032) |
| FR-11 | 4/4 | [TC-032](#tc-032) |
| FR-12 | 3/3 | [TC-034](#tc-034), [TC-038](#tc-038) |
| FR-13 | 7/7 | [TC-034](#tc-034), [TC-035](#tc-035), [TC-036](#tc-036), [TC-037](#tc-037), [TC-045](#tc-045) |
| FR-14 | 6/6 | [TC-038](#tc-038), [TC-039](#tc-039), [TC-042](#tc-042) |
| FR-15 | 3/3 | [TC-038](#tc-038), [TC-039](#tc-039) |
| FR-16 | 3/3 | [TC-039](#tc-039) |
| FR-17 | 3/3 | [TC-040](#tc-040) |
| FR-18 | 4/4 | [TC-041](#tc-041) |
| FR-19 | 6/6 | [TC-023](#tc-023), [TC-043](#tc-043), [TC-044](#tc-044), [TC-045](#tc-045) |
| DRV-01 | 4/4 | [TC-005](#tc-005), [TC-006](#tc-006), [TC-011](#tc-011) |
| DRV-02 | 6/6 | [TC-003](#tc-003), [TC-006](#tc-006), [TC-012](#tc-012) |
| DRV-03 | 4/4 | [TC-003](#tc-003), [TC-013](#tc-013) |
| DRV-04 | 8/8 | [TC-004](#tc-004), [TC-006](#tc-006), [TC-014](#tc-014), [TC-015](#tc-015), [TC-033](#tc-033) |
| DRV-05 | 6/6 | [TC-004](#tc-004), [TC-006](#tc-006), [TC-016](#tc-016) |
| DRV-06 | 6/6 | [TC-006](#tc-006), [TC-007](#tc-007), [TC-016](#tc-016), [TC-017](#tc-017) |
| DRV-07 | 7/7 | [TC-005](#tc-005), [TC-006](#tc-006), [TC-008](#tc-008), [TC-018](#tc-018) |
| DRV-08 | 6/6 | [TC-005](#tc-005), [TC-009](#tc-009), [TC-019](#tc-019), [TC-020](#tc-020), [TC-032](#tc-032) |
| DRV-09 | 5/5 | [TC-009](#tc-009), [TC-019](#tc-019), [TC-020](#tc-020) |
| DRV-10 | 4/4 | [TC-009](#tc-009), [TC-019](#tc-019), [TC-020](#tc-020) |
| DRV-11 | 7/7 | [TC-009](#tc-009), [TC-019](#tc-019), [TC-020](#tc-020), [TC-021](#tc-021) |
| DRV-12 | 7/7 | [TC-004](#tc-004), [TC-010](#tc-010), [TC-022](#tc-022) |

## 10. Execution Record and Defect Traceability

I will maintain execution evidence separately in the execution report and evidence directory. Use one execution record per case/variant and firmware revision, keeping actual observations distinguishable from expected results.

| Field | Value to record |
|---|---|
| Test case ID and variant | |
| Execution date | |
| Firmware commit/build/configuration | |
| Environment and test fixture | |
| Test data | |
| Actual result and measured values (where applicable) | |
| Measurement resolution (where applicable) | |
| Condition-specific observations | |
| Status (Pass / Fail / Blocked / Not Run) | |
| Evidence location | |
| Related defect ID / blocking issue | |

The current design baseline contains no execution verdicts. Record results during execution, link reproduced defects or static findings to their relevant requirement/condition and test case IDs, and retain verification evidence for confirmation and regression testing. Do not replace historical test evidence.

## 11. Revision History

| Version | Date | Author | Description |
|---|---|---|---|
| 1.0 | 25 December 2026 | Bahaa Magdy | Initial approved test suite covering all 162 test conditions across 35 requirement groups. |
| 1.1 | 26 December 2026 | Bahaa Magdy | Editorial revision updating the legacy test cases reference. All approved test case specifications, expected results and execution criteria remain unchanged. |
