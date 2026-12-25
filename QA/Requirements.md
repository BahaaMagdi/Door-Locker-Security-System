# Software Requirements Specification (SRS)
## Door Locker Security System

## 1. Document Information

| Item | Description |
|---|---|
| Project | Door Locker Security System |
| Document | Software Requirements Specification |
| Author | Bahaa Magdy |
| Version | 1.2 |
| Date | 25 December 2026 |
| Status | Approved — editorial revision of v1.1; all six initial clarifications remain resolved |
| Requirements Source | Final_Project.pdf |
| Specification Author | Eng. Mohamed Tarek |

## 2. Purpose

I prepared this specification to document the system, functional and software driver requirements of the Door Locker Security System, based on the original project specification provided by Eng. Mohamed Tarek.

I use these requirements as the test basis for:

- Requirements analysis.
- Test planning.
- Test case design.
- Requirements traceability.
- Software verification and validation.
- Defect identification and reporting.

I developed this project as part of my embedded systems course to gain practical experience in embedded software development, peripheral drivers, layered architecture and inter-ECU communication. My verification and validation activities focus on the instructor's specification, the Proteus simulation and static review of the firmware and documentation. This is an educational project, not a product intended for production or physical deployment. The optional quality enhancements listed in Section 9 are not additional mandatory acceptance criteria.

## 3. System Overview

I designed the Door Locker Security System as a password-controlled embedded system using two ATmega32 microcontrollers communicating through UART. The system consists of two electronic control units:

### 3.1 HMI ECU

The Human Machine Interface ECU is responsible for interaction with the user through a keypad and LCD.

### 3.2 Control ECU

The Control ECU is responsible for system processing, password validation, EEPROM storage, motor control and alarm activation.

## 4. System Requirements

| ID | Requirement | Source |
|---|---|---|
| SYS-01 | The system shall use two ATmega32 microcontrollers operating at a frequency of 8 MHz. | Page 1 |
| SYS-02 | Both ECUs shall follow a layered software architecture consisting of Application, HAL and MCAL layers. | Page 1 |
| SYS-03 | The HMI ECU shall interact with the user through a 2×16 LCD and a 4×4 keypad. Its responsibilities shall be limited to user input and message display, including the required display timing. | Pages 1–2 |
| SYS-04 | The Control ECU shall perform system processing and decision-making, including password verification, EEPROM storage, door operation and alarm activation. | Pages 1–2 |

## 5. Functional Requirements

### 5.1 Password Creation

| ID | Requirement | Source |
|---|---|---|
| FR-01 | The system shall prompt the user to create and confirm a password consisting of exactly five numeric digits. | Page 2 |
| FR-02 | The LCD shall display an asterisk (`*`) for every password digit entered during password creation and confirmation. | Page 2 |
| FR-03 | The system shall provide a keypad confirmation key for password submission. The HMI ECU shall communicate the submitted password entries to the Control ECU through UART. | Page 2 |
| FR-04 | The Control ECU shall compare the password and its confirmation. The password shall be stored in EEPROM only when both entries match, after which the system shall proceed to the main menu. | Page 3 |
| FR-05 | If the password and its confirmation do not match, the system shall repeat the password creation process. | Page 3 |

### 5.2 Main Menu

| ID | Requirement | Source |
|---|---|---|
| FR-06 | When awaiting a user operation, the system shall display the main menu containing the Open Door (+) and Change Password (-) options. | Page 3 |

### 5.3 Door Operation

| ID | Requirement | Source |
|---|---|---|
| FR-07 | When Open Door is selected, the system shall request the current password. The HMI ECU shall submit the password through UART, and the Control ECU shall verify it against the password stored in EEPROM before authorizing door operation. | Page 3 |
| FR-08 | Following successful authentication, the motor shall rotate clockwise for 15 seconds to unlock the door. | Page 3 |
| FR-09 | Following the unlocking phase, the motor shall remain stationary for 3 seconds. | Page 3 |
| FR-10 | Following the holding phase, the motor shall rotate anticlockwise for 15 seconds to lock the door. | Page 3 |
| FR-11 | The LCD shall display the corresponding unlocking and locking status messages during the associated motor operations. | Page 3 |

### 5.4 Password Modification

| ID | Requirement | Source |
|---|---|---|
| FR-12 | When Change Password is selected, the system shall request and verify the existing password before allowing password modification. | Page 4 |
| FR-13 | Following successful authentication, the system shall repeat the password creation and confirmation process described in FR-01 through FR-05. | Page 4 |

### 5.5 Security Lockout

| ID | Requirement | Source |
|---|---|---|
| FR-14 | During authentication for door opening or password modification, the system shall allow a maximum of three consecutive incorrect password attempts before activating the security lockout. A correct entry within the allowed attempts shall permit the requested operation. | Pages 4–5 |
| FR-15 | Following the third consecutive incorrect authentication attempt, the Control ECU shall activate the buzzer for 60 seconds. | Page 5 |
| FR-16 | The LCD shall display an error message for 60 seconds during the security lockout. | Page 5 |
| FR-17 | The system shall not accept keypad input during the security lockout period. | Page 5 |
| FR-18 | After completion of the security lockout period, the system shall deactivate the alarm and return to the main menu. | Page 5 |

### 5.6 Password Persistence — Supplementary Requirement

| ID | Requirement | Source |
|---|---|---|
| FR-19 | Following a system restart or power cycle, if a previously confirmed valid password is stored in EEPROM, the system shall reuse that password and proceed to the main menu without requesting password creation again. Subsequent authentication shall use the stored password. If no valid initialized password exists on first use, the password creation process shall be initiated. | Project clarification CLR-02 |

I included FR-19 as a supplementary requirement for this educational project. It is separate from the original instructor specification.

## 6. Software Driver Requirements

### DRV-01 — GPIO Driver

- The GPIO driver shall be based on the driver implemented during the embedded systems course.
- The same GPIO driver shall be used in both ECUs.

**Source:** Page 6.

### DRV-02 — LCD Driver

- The system shall use a 2×16 character LCD.
- The LCD driver shall be based on the course implementation.
- The LCD driver shall support the selected 4-bit or 8-bit data mode.
- The LCD shall be connected to the HMI ECU.
- The LCD control and data pins may be selected by the developer.

**Source:** Page 6.

### DRV-03 — Keypad Driver

- The system shall use a 4×4 keypad.
- The keypad shall be connected to the HMI ECU.
- The keypad connection pins may be selected by the developer.

**Source:** Page 6.

### DRV-04 — DC Motor Driver

- The DC motor driver shall be based on the driver implemented in the fan controller project.
- The motor shall operate at maximum speed (100% commanded PWM duty cycle) during the required rotation phases for verification of the instructor specification. A separately identified 50% PWM demonstration configuration is permitted for visual clarity, but does not satisfy DRV-04 verification.
- The motor shall be connected to the Control ECU.
- The motor connection pins may be selected by the developer.

**Source:** Page 6.

### DRV-05 — EEPROM Driver

- The system shall use the external EEPROM driver implemented during the course.
- EEPROM communication shall be performed through I2C.
- The external EEPROM shall be connected to the Control ECU.

**Source:** Page 6.

### DRV-06 — I2C Driver

- The I2C driver shall be based on the driver implemented during the course.
- The Control ECU shall use the I2C driver to communicate with the external EEPROM.
- I2C initialization shall accept a pointer to a configuration structure of type `TWI_ConfigType`.
- The initialization function shall use the following interface:

`void TWI_init(const TWI_ConfigType *Config_Ptr);`

The configuration structure shall contain:

| Field | Type |
|---|---|
| address | TWI_Address |
| bit_rate | TWI_BaudRate |

Both configuration types shall be defined using an appropriate `uint8`, `uint16`, `uint32` or enumeration type.

**Source:** Pages 6–7.

### DRV-07 — UART Driver

- The UART driver shall be based on the driver implemented during the course.
- The same UART driver shall be used in both ECUs.
- UART initialization shall accept a pointer to a configuration structure of type `UART_ConfigType`.
- The initialization function shall use the following interface:

`void UART_init(const UART_ConfigType *Config_Ptr);`

The configuration structure shall contain:

| Field | Type |
|---|---|
| bit_data | UART_BitData |
| parity | UART_Parity |
| stop_bit | UART_StopBit |
| baud_rate | UART_BaudRate |

The configuration types shall be defined using an appropriate `uint8`, `uint16`, `uint32` or enumeration type.

**Source:** Page 7.

### DRV-08 — Timer1 Configuration

- The same Timer1 driver shall be used in both ECUs.
- The HMI ECU shall use Timer1 to control the duration of displayed door status messages.
- The Control ECU shall use Timer1 to control motor operation timing.
- Timer1 shall support initialization through a configuration structure.

The configuration structure shall contain:

| Field | Type |
|---|---|
| initial_value | uint16 |
| compare_value | uint16 |
| prescaler | Timer1_Prescaler |
| mode | Timer1_Mode |

The compare value shall be used in compare mode.

The prescaler and mode types shall be defined using `uint8` or enumeration types.

**Source:** Pages 7–8.

### DRV-09 — Timer1 Interrupts and Callbacks

- The Timer1 driver shall use interrupts.
- The Timer1 driver shall support callback registration and invocation.
- Interrupt service routines shall be implemented for normal and compare modes.

**Source:** Page 8.

### DRV-10 — Timer1 Operating Modes

The Timer1 driver shall support:

- Normal mode.
- Compare mode.
- Mode selection through the Timer1 configuration structure.

**Source:** Page 8.

### DRV-11 — Timer1 Driver Interfaces

The Timer1 driver shall provide the following interfaces:

| Function | Description |
|---|---|
| `Timer1_init(const Timer1_ConfigType *Config_Ptr)` | Initialize Timer1 using the provided configuration. |
| `Timer1_deInit(void)` | Disable Timer1. |
| `Timer1_setCallBack(void (*a_ptr)(void))` | Register the callback function. |

All three functions shall have a `void` return type.

**Source:** Page 8.

### DRV-12 — Buzzer Driver

- The system shall implement a buzzer driver.
- The buzzer shall be connected to the Control ECU.
- The buzzer pin shall be selected through static configuration.
- The buzzer driver shall control the buzzer through the GPIO driver.

The driver shall provide the following interfaces:

| Function | Description |
|---|---|
| `Buzzer_init()` | Configure the buzzer pin as an output and deactivate the buzzer. |
| `Buzzer_on(void)` | Activate the buzzer. |
| `Buzzer_off(void)` | Deactivate the buzzer. |

All three functions shall have a `void` return type.

**Source:** Page 9.

## 7. Requirements Summary

| Category | Requirement Groups |
|---|---:|
| System Requirements | 4 |
| Functional Requirements — instructor specification | 18 |
| Software Driver Requirements | 12 |
| Subtotal — original instructor requirement groups | 34 |
| Supplementary Functional Requirement (FR-19) | 1 |
| **Total — agreed educational baseline** | **35** |

Each driver requirement group may contain multiple individually verifiable conditions.

## 8. Requirements Clarifications

During requirements analysis, I resolved the following points to establish clear acceptance criteria for testing. Any decision that extends the original instructor specification is identified separately.

| ID | Resolution | Status |
|---|---|---|
| CLR-01 | Use the approved simulation-time tolerances listed in Section 8.1. | Closed |
| CLR-02 | Reuse the previously confirmed valid EEPROM password after restart or power cycle; see additional requirement FR-19. | Closed |
| CLR-03 | UART communication fault recovery is not a mandatory requirement of the original specification and remains an optional enhancement. Normal communication between both ECUs remains in scope. | Closed — optional |
| CLR-04 | EEPROM communication and storage fault recovery are not mandatory requirements of the original specification and remain optional enhancements. Normal EEPROM read/write and password verification remain in scope. | Closed — optional |
| CLR-05 | Use the 100% PWM verification configuration for DRV-04; a separately identified 50% PWM configuration may be used for demonstrations. | Closed |
| CLR-06 | Readable LCD message abbreviations are acceptable when they preserve the intended meaning, indicate the correct system state and appear during the required operation. | Closed |

### 8.1 Approved Timing Acceptance Criteria

| Operation | Requirement | Nominal duration | Tolerance | Acceptable simulation-time range |
|---|---|---:|---:|---:|
| Unlocking | FR-08 | 15 s | ±0.5 s | 14.5–15.5 s |
| Holding | FR-09 | 3 s | ±0.5 s | 2.5–3.5 s |
| Locking | FR-10 | 15 s | ±0.5 s | 14.5–15.5 s |
| Buzzer activation | FR-15 | 60 s | ±1 s | 59–61 s |
| LCD lockout error message | FR-16 | 60 s | ±1 s | 59–61 s |

I defined these inclusive tolerance ranges for the simulation-based QA assessment; the original instructor specification does not specify timing tolerances. Measurements shall use simulation time with sufficient resolution.

### 8.2 LCD Message Acceptance Criteria

Exact reproduction of the instructor's wording is not mandatory if the displayed text is readable and communicates the intended state, fits the available 2×16 LCD display, and appears during the correct operation. For example, `plz enter pass:` may be accepted as a meaningful password-entry prompt.

Implementation-specific behavior shall not automatically be considered an approved requirement.

## 9. Proposed Quality Enhancements

I identified the following optional software improvements as opportunities for further embedded software development and QA practice. They are not part of the instructor's mandatory requirements and do not change the acceptance criteria for the course project.

- UART and I2C communication timeouts.
- Improved fault handling and recovery.
- Secure password storage, as an optional security-learning exercise.
- Atomic password updates and storage integrity checking.
- Keypad debounce and release detection.
- Automated software unit testing.
- Continuous integration using GitHub Actions.

I have kept these proposed improvements software-focused because the project is evaluated in Proteus. Physical door position verification, additional hardware and production-grade security evaluation are not part of this educational simulation project.

## 10. Requirements Traceability and Verification

I will maintain traceability by referencing each requirement's unique identifier in the applicable test documentation.

Verification methods may include:

- Static requirements review.
- Source-code inspection.
- Functional testing.
- Integration testing.
- Driver-level testing.
- Boundary value analysis.
- State transition testing.
- Fault injection and recovery testing where applicable within the simulation and agreed test scope.

I will maintain detailed test coverage, execution results and defect information in separate QA documents.

## 11. Reference

Eng. Mohamed Tarek, Final Project — Door Locker Security System, original embedded systems course specification, pages 1–9.

## 12. Revision History

| Version | Date | Author | Description |
|---|---|---|---|
| 0.1 | 25 December 2026 | Bahaa Magdy | Initial draft derived from the original instructor specification. |
| 1.0 | 25 December 2026 | Bahaa Magdy | Approved educational project baseline; clarified simulation scope and removed door position sensors from proposed enhancements. |
| 1.1 | 25 December 2026 | Bahaa Magdy | Approved revision recording all six clarification decisions and adding FR-19 as a supplementary requirement. |
| 1.2 | 25 December 2026 | Bahaa Magdy | Approved editorial revision for clarity and readability; no changes to requirement groups or acceptance criteria. |
