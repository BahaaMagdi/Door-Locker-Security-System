# Software Requirements Specification (SRS)
## Door Locker Security System

## 1. Document Information

| Item | Description |
|---|---|
| Project | Door Locker Security System |
| Document | Software Requirements Specification |
| Author | Bahaa Magdy |
| Version | 1.0 |
| Date | 25 December 2026 |
| Status | Approved educational project baseline; open clarifications listed in Section 8 |
| Requirements Source | Final_Project.pdf |
| Specification Author | Eng. Mohamed Tarek |

## 2. Purpose

This document defines the system, functional and software driver requirements for the Door Locker Security System based on the original instructor-provided project specification.

It establishes a structured test basis for:

- Requirements analysis.
- Test planning.
- Test case design.
- Requirements traceability.
- Software verification and validation.
- Defect identification and reporting.

This project is intended for educational purposes to demonstrate embedded software development, peripheral driver implementation, layered architecture and inter-ECU communication. Verification and validation activities are limited to the instructor's specification and the Proteus simulation environment, supported by static review of the firmware and documentation. Production readiness and physical deployment are outside the project scope. Proposed software quality enhancements are not additional mandatory acceptance criteria for the original course project.

## 3. System Overview

The Door Locker Security System is a password-controlled embedded system designed using two ATmega32 microcontrollers communicating through UART.

The system consists of two electronic control units:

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
- The motor shall operate at maximum speed during the required rotation phases using Timer0 PWM.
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
| Functional Requirements | 18 |
| Software Driver Requirements | 12 |
| **Total** | **34** |

Each driver requirement group may contain multiple individually verifiable conditions.

## 8. Requirements Clarifications

The following points are not fully defined in the original specification and require clarification before establishing definitive acceptance criteria.

| ID | Clarification | Status |
|---|---|---|
| CLR-01 | Determine acceptable timing tolerances for the 15-second, 3-second and 60-second operations. | Open |
| CLR-02 | Determine whether an existing EEPROM password shall be reused following a system restart or power cycle. | Open |
| CLR-03 | Define the expected behavior when communication between ECUs is interrupted. | Open |
| CLR-04 | Define the required behavior if EEPROM communication or storage fails. | Open |
| CLR-05 | Confirm whether the simulation-specific 50% PWM setting is an approved deviation from the maximum-speed requirement. | Open |
| CLR-06 | Confirm permitted LCD message abbreviations where the specified wording exceeds the available display width. | Open |

Implementation-specific behavior shall not automatically be considered an approved requirement.

## 9. Proposed Quality Enhancements

The following optional software-focused enhancements are outside the explicitly defined instructor requirements and may be considered for educational development and QA practice. They do not expand the mandatory acceptance criteria of the original course project.

- UART and I2C communication timeouts.
- Improved fault handling and recovery.
- Secure password storage, as an optional security-learning exercise.
- Atomic password updates and storage integrity checking.
- Keypad debounce and release detection.
- Automated software unit testing.
- Continuous integration using GitHub Actions.

Additional physical hardware, physical door position verification and production-grade security evaluation are outside the scope of this educational simulation project.

## 10. Requirements Traceability and Verification

Each requirement shall be referenced by its unique identifier in applicable test documentation.

The following verification methods may be used:

- Static requirements review.
- Source-code inspection.
- Functional testing.
- Integration testing.
- Driver-level testing.
- Boundary value analysis.
- State transition testing.
- Fault injection and recovery testing where applicable within the simulation and agreed test scope.

Detailed test coverage, execution results and defect information shall be maintained in separate QA documents.

## 11. Reference

Eng. Mohamed Tarek, Final Project — Door Locker Security System, original embedded systems course specification, pages 1–9.

## 12. Revision History

| Version | Date | Author | Description |
|---|---|---|---|
| 0.1 | 25 December 2026 | Bahaa Magdy | Initial draft derived from the original instructor specification. |
| 1.0 | 25 December 2026 | Bahaa Magdy | Approved educational project baseline; clarified simulation scope and removed door position sensors from proposed enhancements. |
