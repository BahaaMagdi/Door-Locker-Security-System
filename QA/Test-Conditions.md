# Test Conditions
## Door Locker Security System

## 1. Document Information

| Item | Description |
|---|---|
| Project | Door Locker Security System |
| Document | Test Conditions |
| Document ID | COND-DLSS-001 |
| Author | Bahaa Magdy |
| Version | 1.1 |
| Date | 26 December 2026 |
| Status | Approved |
| Requirements baseline | Requirements.md v1.1 |
| Test plan baseline | Test-Plan.md v1.1 |

## 2. Purpose and Test Basis

This document identifies the testable conditions for the Door Locker Security System before detailed test case design. It establishes traceability to the 35 approved requirement groups and supports risk-based prioritization and selection of test design techniques.

The test basis consists of:

- [Requirements.md](Requirements.md), version 1.1 — primary basis for expected behavior.
- [Test-Plan.md](Test-Plan.md), version 1.1 — testing scope, approaches and acceptance criteria.
- `Final_Project.pdf` — original instructor specification.
- [Legacy Test Cases](../Docs/Archive/Legacy-Test-Cases.md) — superseded preliminary test cases retained for historical reference.
- HMI ECU and Control ECU source code and the Proteus simulation — supporting technical evidence.

Where implementation behavior differs from the approved requirements, the requirements determine the expected results.

The conditions apply to the educational project and its simulation environment. Identification of a condition does not constitute execution or verification of that condition.

## 3. Identification, Approach and Priority

Each condition is identified by its associated requirement and an alphabetical suffix. For example, `COND-FR-14a` identifies condition a of FR-14. In the tables below, the condition ID is formed by adding the displayed suffix to `COND-` followed by the requirement ID.

| Code | Verification approach |
|---|---|
| S | Static verification |
| C | Component testing |
| I | Component integration testing |
| E2E | End-to-end system testing |

| Priority | Description |
|---|---|
| P1 — High | Critical functionality, authentication, timing, password integrity or blocking dependencies |
| P2 — Medium | Supporting functionality, input handling and peripheral behavior |
| P3 — Low | Lower-risk or optional exploratory scenarios |

Priorities and approaches are assigned at the requirement-group level. Applicable approaches and priorities for individual test cases will be refined during detailed test design.

## 4. System Requirement Test Conditions

| Requirement | Test conditions | Approach | Priority |
|---|---|---|---|
| SYS-01 — Microcontrollers | a. Presence of two ATmega32 microcontrollers; b. configuration of both microcontrollers at 8 MHz; c. consistency between firmware clock configuration and simulation settings. | S | P1 |
| SYS-02 — Layered architecture | a. Application, HAL and MCAL layers in the HMI ECU; b. Application, HAL and MCAL layers in the Control ECU; c. separation of responsibilities between layers. | S | P2 |
| SYS-03 — HMI ECU | a. User input through a 4×4 keypad; b. user interaction through a 2×16 LCD; c. HMI control of display timing; d. separation of user interaction from system decision-making. | S, I, E2E | P1 |
| SYS-04 — Control ECU | a. Password verification by the Control ECU; b. EEPROM storage and retrieval; c. motor operation control; d. alarm activation control; e. system decision-making by the Control ECU. | S, I, E2E | P1 |

## 5. Functional Requirement Test Conditions

### 5.1 Password Creation and Confirmation

| Requirement | Test conditions | Approach | Priority |
|---|---|---|---|
| FR-01 — Password creation | a. Password creation prompt; b. password confirmation prompt; c. acceptance of exactly five numeric digits; d. handling of fewer than five digits; e. handling of additional digits beyond five; f. handling of non-numeric keypad keys without including them as password digits; g. acceptance of passwords containing leading zeros and digits 0–9. | E2E | P1 |
| FR-02 — Password masking | a. One asterisk displayed per digit during creation; b. one asterisk displayed per digit during confirmation; c. actual password digits not displayed during creation or confirmation. | E2E | P2 |
| FR-03 — Password submission | a. Submission using the designated confirmation key; b. password submission behavior before confirmation; c. UART transmission of submitted password entries; d. integrity of password data received by the Control ECU. | I, E2E | P1 |
| FR-04 — Matching passwords | a. Comparison of identical password entries; b. EEPROM storage following a successful match; c. prevention of storing an unconfirmed or mismatched password; d. transition to the main menu after successful initialization. | I, E2E | P1 |
| FR-05 — Mismatched passwords | a. Detection of mismatched password entries; b. return to password creation following a mismatch; c. repeated password confirmation mismatches; d. successful password creation following previous mismatches. | E2E | P1 |

### 5.2 Main Menu and Authentication

| Requirement | Test conditions | Approach | Priority |
|---|---|---|---|
| FR-06 — Main menu | a. Display of the Open Door (+) option; b. display of the Change Password (-) option; c. correct operation selection using each designated key; d. handling of unrelated keypad input while awaiting operation selection. | E2E | P2 |
| FR-07 — Open Door authentication | a. Current password requested after selecting Open Door; b. password transmission through UART; c. stored password retrieved from EEPROM; d. authorization following a correct password; e. prevention of motor operation following an incorrect password. | I, E2E | P1 |

### 5.3 Door Unlocking and Locking

| Requirement | Test conditions | Approach | Priority |
|---|---|---|---|
| FR-08 — Unlocking | a. Clockwise motor rotation following successful authentication; b. unlocking duration within 14.5–15.5 s. | E2E | P1 |
| FR-09 — Holding | a. Motor remains stationary following the unlocking phase; b. holding duration within 2.5–3.5 s. | E2E | P1 |
| FR-10 — Locking | a. Anticlockwise motor rotation following the holding phase; b. locking duration within 14.5–15.5 s; c. motor stops after completion of the locking phase. | E2E | P1 |
| FR-11 — LCD status messages | a. Unlocking message displayed during clockwise rotation; b. locking message displayed during anticlockwise rotation; c. synchronization between LCD messages and motor operation; d. readable messages that fit the 2×16 LCD. | I, E2E | P2 |

### 5.4 Password Modification

| Requirement | Test conditions | Approach | Priority |
|---|---|---|---|
| FR-12 — Change Password authentication | a. Existing password requested after selecting Change Password; b. access to password modification following successful authentication; c. prevention of password modification following incorrect authentication. | E2E | P1 |
| FR-13 — Password modification | a. Creation and confirmation of a new five-digit password; b. masking and submission according to FR-01 through FR-03; c. storage of a matching new password; d. handling of a mismatch between the new password and its confirmation; e. preservation of the previous password until the new password is successfully confirmed; f. successful authentication using the new password; g. rejection of the previous password after successful replacement with a different password. | I, E2E | P1 |

### 5.5 Security Lockout and Alarm

| Requirement | Test conditions | Approach | Priority |
|---|---|---|---|
| FR-14 — Maximum incorrect attempts | a. First incorrect authentication attempt; b. second consecutive incorrect authentication attempt; c. third consecutive incorrect authentication attempt; d. successful authentication on the first, second or third attempt; e. reset of the consecutive incorrect attempt count following successful authentication; f. application of the attempt limit during both Open Door and Change Password operations. | E2E | P1 |
| FR-15 — Buzzer activation | a. Buzzer remains inactive before the lockout threshold; b. buzzer activation after the third consecutive incorrect authentication attempt; c. buzzer activation duration within 59–61 s. | I, E2E | P1 |
| FR-16 — Error message | a. Error message displayed during security lockout; b. error message displayed for 59–61 s; c. readability and correct meaning of the error message. | E2E | P1 |
| FR-17 — Keypad lockout | a. Numeric keypad input ignored during lockout; b. Open Door and Change Password commands ignored during lockout; c. confirmation key does not authorize an operation during lockout. | E2E | P1 |
| FR-18 — Lockout recovery | a. Buzzer deactivation after the lockout period; b. return to the main menu; c. restoration of keypad interaction; d. successful authentication following lockout recovery. | E2E | P1 |

### 5.6 Password Persistence

| Requirement | Test conditions | Approach | Priority |
|---|---|---|---|
| FR-19 — Password persistence | a. First-use behavior when no valid initialized password exists in EEPROM; b. existing password retained following system restart; c. existing password retained following a simulated power cycle that preserves EEPROM contents; d. transition directly to the main menu when a valid stored password exists; e. authentication using the retained password; f. retention of a successfully modified password following restart. | I, E2E | P1 |

FR-19 is the additional requirement established by approved clarification CLR-02.

## 6. Software Driver Requirement Test Conditions

| Requirement | Test conditions | Approach | Priority |
|---|---|---|---|
| DRV-01 — GPIO | a. Consistency of GPIO driver implementations between ECUs; b. alignment with the course driver where reference material is available; c. correct configuration of representative input and output pins; d. correct GPIO read and write operations. | S, C | P2 |
| DRV-02 — LCD | a. Use of a 2×16 LCD; b. connection to the HMI ECU; c. support for the selected data mode; d. consistency between configured and connected pins; e. correct character and message display; f. alignment with the course implementation where verifiable. | S, C, I | P2 |
| DRV-03 — Keypad | a. Use of a 4×4 keypad; b. connection to the HMI ECU; c. correct detection and mapping of keypad keys; d. consistency between configured and connected pins. | S, C, I | P2 |
| DRV-04 — DC motor | a. Alignment with the fan controller driver where verifiable; b. connection to the Control ECU; c. correct motor pin configuration; d. clockwise rotation; e. anticlockwise rotation; f. motor stopping; g. Timer0 PWM speed control; h. 100% commanded PWM duty cycle during required rotation phases. | S, C, I | P1 |
| DRV-05 — EEPROM | a. Alignment with the course EEPROM driver where verifiable; b. connection to the Control ECU; c. communication through I2C; d. successful data writing; e. successful data reading; f. integrity of stored and retrieved data. | S, C, I | P1 |
| DRV-06 — I2C | a. Alignment with the course I2C driver where verifiable; b. correct `TWI_init()` interface; c. correct configuration structure and field names; d. valid address and bit-rate data types; e. correct application of configuration parameters; f. successful communication with the external EEPROM. | S, C, I | P2 |
| DRV-07 — UART | a. Consistency of UART driver implementations between ECUs; b. alignment with the course UART driver where verifiable; c. correct `UART_init()` interface; d. correct configuration structure, fields and data types; e. correct baud rate, parity, data bit and stop bit configuration; f. successful data transmission and reception between ECUs; g. integrity of transmitted and received data. | S, C, I | P1 |
| DRV-08 — Timer1 configuration | a. Consistency of Timer1 drivers between ECUs; b. correct configuration structure, fields and data types; c. correct application of initial value and prescaler; d. application of compare value in compare mode; e. HMI display timing control; f. Control ECU motor timing. | S, C, I | P1 |
| DRV-09 — Timer1 interrupts | a. Interrupt-based operation; b. normal-mode ISR; c. compare-mode ISR; d. successful callback registration; e. callback invocation following the appropriate interrupt. | S, C | P2 |
| DRV-10 — Timer1 modes | a. Support for normal mode; b. support for compare mode; c. correct mode selection through the configuration structure; d. correct operation in each supported mode. | S, C | P2 |
| DRV-11 — Timer1 interfaces | a. Correct `Timer1_init()` interface; b. correct `Timer1_deInit()` interface; c. correct `Timer1_setCallBack()` interface; d. correct return and parameter types; e. successful timer initialization; f. successful timer deinitialization; g. successful callback registration. | S, C | P2 |
| DRV-12 — Buzzer | a. Connection to the Control ECU; b. static pin configuration; c. GPIO-based control; d. correct driver interfaces and return types; e. initialization of the buzzer pin as an output with the buzzer inactive; f. successful buzzer activation; g. successful buzzer deactivation. | S, C, I | P2 |

## 7. Test Design Techniques

| Technique | Planned application |
|---|---|
| Equivalence partitioning | Valid and invalid password inputs; matching and mismatching passwords |
| Boundary value analysis | Password length and number of consecutive incorrect authentication attempts |
| Decision table testing | Authentication and security lockout decisions |
| State transition testing | Password setup, main menu, authentication, unlocking, locking and lockout recovery |
| Statement testing | Relevant application and driver statements |
| Branch testing | Password comparison decisions, timer configuration and application control flow |
| Error guessing | Stale authentication results, unintended EEPROM updates and unexpected input sequences |
| Static review | Architecture, driver interfaces, register configuration and data types |

### 7.1 Password Length Boundaries

| Number of digits | Classification |
|---:|---|
| 4 | Invalid length |
| 5 | Valid length |
| 6 | Invalid length |

Only a five-digit numeric credential may be accepted as a valid password. The handling of additional key presses is implementation-dependent provided the requirement is satisfied.

### 7.2 Authentication Decision Table

| Condition / action | Rule 1 | Rule 2 | Rule 3 | Rule 4 |
|---|---|---|---|---|
| Password correct | Yes | No | No | No |
| Consecutive incorrect attempts after submission | 0 | 1 | 2 | 3 |
| Permit requested operation | Yes | No | No | No |
| Permit another authentication attempt before lockout | — | Yes | Yes | No |
| Activate buzzer | No | No | No | Yes |
| Activate security lockout | No | No | No | Yes |

The decision table applies to both Open Door and Change Password authentication. The limit does not apply to creation and confirmation mismatches under FR-05.

## 8. Verification Considerations

- Measure the unlocking, holding, locking, buzzer and error-message durations individually using simulation time and the inclusive ranges established in Requirements.md v1.1.
- Accept readable LCD abbreviations that preserve the intended meaning, display the correct state and fit the 2×16 display.
- Verify DRV-04 against a separately identified 100% commanded PWM configuration. Record the original 50% configuration as a deviation from DRV-04; a 50% demonstration configuration does not satisfy this requirement. Any firmware configuration change requires separate approval and version tracking.
- Execute dynamic tests against recorded firmware artifacts built from the identified source revision, in accordance with Test-Plan.md v1.1.
- Verify course-driver reuse against the original driver references where available. If the references are unavailable, record the evidence limitation rather than claiming full verification.
- Use separate, versioned test harnesses for isolated component verification where necessary. Report white-box coverage only when it can be measured.
- Keep optional UART and EEPROM fault-recovery enhancements outside mandatory verification. The normal communication and storage paths remain in scope.
- Assess simulated motor direction, commanded PWM and timing without requiring physical door-position feedback.

## 9. Requirements Coverage

| Category | Requirement groups | Groups mapped to conditions | Test conditions |
|---|---:|---:|---:|
| System requirements | 4 | 4 | 15 |
| Functional requirements | 19 | 19 | 77 |
| Software driver requirements | 12 | 12 | 70 |
| **Total** | **35** | **35** | **162** |

All 35 requirement groups (100%) are mapped to test conditions. This is test analysis coverage only; it does not indicate test execution, successful verification or a pass rate.

## 10. Test Design and Traceability

Detailed test cases will be defined in Test-Cases.md using the condition IDs and approved requirements. A single test case may cover multiple conditions, and a single condition may require multiple test cases. The Requirements Traceability Matrix will associate requirements, conditions, test cases and subsequent results or defects.

New detailed test cases will initially be assigned the status `Not Run`. Static findings will remain distinguishable from defects reproduced during dynamic testing.

## 11. Revision History

| Version | Date | Author | Description |
|---|---|---|---|
| 1.0 | 25 December 2026 | Bahaa Magdy | Initial approved test conditions covering all 35 requirement groups and 162 test conditions. |
| 1.1 | 26 December 2026 | Bahaa Magdy | Editorial revision updating the legacy test cases reference. All 162 approved test conditions remain unchanged. |
