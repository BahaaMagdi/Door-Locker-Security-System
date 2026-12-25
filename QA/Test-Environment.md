# Test Environment Record

## 1. Document Control

| Field | Value |
|---|---|
| Project | Door Locker Security System |
| Document | Test Environment Record |
| Version | 1.1 |
| Author | Bahaa Magdy |
| Date | 25 December 2026 |
| Test execution cycle | Run01 |
| Status | Approved |

## 2. Purpose

I prepared and documented this test environment to establish a controlled, reproducible and traceable configuration for testing the Door Locker Security System.

The environment supports the verification of the approved software requirements through static testing, component testing, integration testing and functional system testing.

The project is an educational embedded systems application evaluated using Proteus simulation.

### 2.1 Reference Documents

- [Requirements.md](Requirements.md) — Version 1.2
- [Test-Plan.md](Test-Plan.md) — Version 1.2
- [Test-Conditions.md](Test-Conditions.md) — Version 1.0
- [Test-Cases.md](Test-Cases.md) — Version 1.0
- [Traceability-Matrix.md](Traceability-Matrix.md) — Version 1.0

## 3. Source Code Baseline

I established the following Git commit as the initial firmware baseline:

`0c13cf141a5ca41d58840eb3ece71b31a1ca0d39`

A separate detached Git worktree was created to isolate test preparation from ongoing repository development.

| Item | Configuration |
|---|---|
| Repository | BahaaMagdi/Door-Locker-Security-System |
| Baseline worktree | DoorLocker-QA-Baseline |
| Eclipse workspace | DoorLocker-QA-Workspace |
| Simulation directory | DoorLocker-QA-Run01 |
| Git HEAD state | Detached |
| Initial working tree | Clean |
| Application source modifications | None detected |

During environment preparation, Eclipse automatically updated the HMI ECU `.cproject` metadata.

I reviewed the differences and accepted the local metadata changes because they did not change the observed compiler configuration or application source code.

The changes were recorded in `HMI_ECU_cproject.diff` and were not committed to the repository.

## 4. Development and Simulation Tools

| Tool | Version or configuration | Purpose |
|---|---|---|
| Operating system | Windows | Host environment |
| Eclipse Platform | 4.42.0 | Integrated development environment |
| AVR Eclipse Plugin | Installed and configured | AVR development and compilation |
| WinAVR | 20100110 | AVR development toolchain |
| AVR-GCC | 4.3.3 | C compilation |
| AVR-Objcopy | 2.19 | Firmware format conversion |
| AVR-Size | 2.19 | Firmware memory utilization analysis |
| GNU Make | 3.81 | Build automation |
| Git | 2.56.1.windows.2 | Version control |
| Git Bash | UCRT64 environment | Git operations and artifact verification |
| Proteus Professional | 9.00.00, Build 40376 | Embedded system simulation |

An additional AVR-GCC installation was present on the host machine. I verified that the active command-line toolchain and Eclipse AVR toolchain paths referenced WinAVR 20100110.

The exact AVR Eclipse Plugin version was not recorded.

## 5. Firmware Build Configuration

Both ECUs were compiled using the same target configuration.

| Parameter | HMI ECU | Control ECU |
|---|---|---|
| Microcontroller | ATmega32 | ATmega32 |
| Clock frequency | 8 MHz | 8 MHz |
| Build configuration | Debug | Debug |
| Optimization | `-Os` | `-Os` |
| C language standard | GNU99 | GNU99 |
| Compiler warnings | `-Wall` | `-Wall` |

The common compiler options recorded in the build logs were:

```
-Wall -g2 -gstabs -Os
-fpack-struct -fshort-enums
-ffunction-sections -fdata-sections
-std=gnu99 -funsigned-char
-funsigned-bitfields
-mmcu=atmega32
-DF_CPU=8000000UL
```

## 6. Firmware Build Results

Both firmware builds completed successfully on 25 December 2026.

| Metric | HMI ECU | Control ECU |
|---|---:|---:|
| Compilation errors | 0 | 0 |
| Compiler warnings | 3 | 1 |
| Program memory usage | 3426 bytes | 5856 bytes |
| Program memory utilization | 10.5% | 17.9% |
| Static data memory usage | 152 bytes | 281 bytes |
| Static data memory utilization | 7.4% | 13.7% |
| Build result | Successful | Successful |

The reported static data memory usage does not represent maximum runtime RAM consumption.

### 6.1 Compiler Warnings

| ECU | Source file | Line | Warning |
|---|---|---:|---|
| HMI | MCAL/timer_1.c | 100 | Function return types not compatible due to 'volatile' |
| Control | MCAL/timer_1.c | 100 | Function return types not compatible due to 'volatile' |
| HMI | HAL/lcd.c | 205 | Implicit declaration of function 'itoa' |
| HMI | HAL/lcd.c | 164 | 'lcd_memory_address' may be used uninitialized |

Four warning occurrences were recorded, representing three distinct warning types.

I retained the original firmware baseline without applying corrective source code changes.

These warnings are static analysis findings and require assessment during formal testing. They are not, by themselves, evidence of runtime failures.

## 7. Firmware Artifact Integrity

I copied the newly compiled ELF artifacts into the isolated simulation directory rather than relying on previously generated simulation binaries.

| ECU | Firmware artifact |
|---|---|
| HMI | Firmware/HMI_ECU-Baseline.elf |
| Control | Firmware/Control_ECU-Baseline.elf |

### 7.1 SHA-256 Checksums

**HMI ECU**

`316ef645c2885ec17b3ef56bfb3c0d70b37a8d63df6e0eb30968d6fe28dff133`

**Control ECU**

`37e4d63aa5b6908970cf0137e56f3432df9bbff570b16f02d40d67f071d98416`

### 7.2 Verification Results

- Both copied firmware artifacts matched their corresponding build outputs byte for byte.
- Both firmware SHA-256 checks passed.
- The final source baseline commit matched the original selected commit.
- No unexpected repository working tree changes were detected.

The firmware checksum verification was repeated after completing simulation environment preparation.

## 8. Proteus Simulation Configuration

I prepared an isolated copy of the original Proteus project:

`Bahaa_Magdy_Final_Project.pdsprj`

The simulation was configured to use the verified ELF firmware artifacts.

### 8.1 Microcontroller Configuration

| Property | MC1_HMI_ECU | MC2_CONTROL_ECU |
|---|---|---|
| MCU | ATmega32 | ATmega32 |
| Program file | HMI_ECU-Baseline.elf | Control_ECU-Baseline.elf |
| Clock source | Internal RC oscillator | Internal RC oscillator |
| CKSEL configuration | 0100 | 0100 |
| Clock frequency | 8 MHz | 8 MHz |

### 8.2 Simulated Components

| Component | Model or configuration |
|---|---|
| Microcontrollers | Two ATmega32 MCUs |
| LCD | LM016L, 16 × 2 |
| Keypad | 4 × 4 |
| External EEPROM | M24C16 |
| EEPROM capacity | 2048 bytes |
| EEPROM data write time | 10 ms |
| Motor driver | L293D |
| Door actuator | DC motor |
| Alarm | Buzzer |
| ECU communication | UART |
| EEPROM communication | I2C |

The original application circuit was retained, with additional measurement connections introduced for test observation.

## 9. Measurement Instruments

I configured two virtual measurement instruments to observe system communication, motor operation and alarm activation.

### 9.1 Digital Oscilloscope

| Channel | Signal | MCU pin | Purpose |
|---|---|---|---|
| A | PWM | Control PB3 | Duty cycle and frequency |
| B | Motor IN1 | Control PA0 | Motor direction |
| C | Motor IN2 | Control PA1 | Motor direction |
| D | Buzzer | Control PC6 | Alarm activation |

Initial configuration:

- Coupling: DC on all four channels.
- Vertical scale: 2 V/div.
- Horizontal timebase: 5 ms/div.
- Trigger mode: Auto.
- Trigger source: Channel A.

### 9.2 Logic Analyser

| Channel | Signal | MCU pin |
|---|---|---|
| A0 | HMI UART TX | HMI PD1 |
| A1 | Control UART TX | Control PD1 |
| A2 | I2C SCL | Control PC0 |
| A3 | I2C SDA | Control PC1 |
| A4 | Motor IN1 | Control PA0 |
| A5 | Motor IN2 | Control PA1 |
| A6 | Buzzer | Control PC6 |
| A7 | Motor PWM | Control PB3 |

The initial capture resolution was configured to 100 ns. Capture resolution and display scale may be adjusted according to the signal under examination.

### 9.3 Preliminary Instrument Validation

Both instruments opened successfully.

The Logic Analyser captured the following idle states:

- UART TX lines: HIGH.
- I2C SCL and SDA: HIGH.
- Motor direction signals: LOW.
- PWM signal: LOW.
- Buzzer signal: LOW.

Active communication capture, PWM measurements and long-duration timing measurements remain subject to validation during the relevant test cases.

Timing requirements shall be evaluated using simulation time rather than host computer elapsed time.

## 10. Test Data and Fixtures

I established controlled EEPROM fixtures to support repeatable password-related testing.

| Fixture ID | Description | Preparation method | Initial status |
|---|---|---|---|
| F0 | Erased EEPROM | Reset persistent model data and inspect memory | Ready |
| F1 | Registered password `12345` | Successful password creation workflow | Pending creation |
| F2 | Changed password `67890` | Successful password change workflow | Pending creation |

The password values are synthetic test data and are not production credentials.

### 10.1 Initial EEPROM Inspection

During the first simulation startup, Proteus reported that 2048 bytes of persistent memory data had been loaded.

Memory inspection revealed previously stored data, including non-erased values in the password and password confirmation storage areas.

Consequently, the initial EEPROM state was unsuitable for test cases requiring an erased EEPROM.

### 10.2 EEPROM Reset Procedure

I established the following procedure to prepare fixture F0:

1. Stop the isolated Proteus simulation.
2. Select Debug → Reset Persistent Model Data.
3. Confirm the reset.
4. Start VSM Debugging.
5. Keep the simulation paused before entering keypad input.
6. Open Debug → I2C Memory Internal Memory - U3.
7. Verify the EEPROM memory contents.

Following the reset, all displayed memory addresses from `0x0000` through `0x07FF` contained `0xFF`.

The password and confirmation storage areas were verified as erased.

This procedure shall be applied when a test case requires fixture F0. It shall not be used during password persistence tests because resetting persistent model data would invalidate their preconditions.

Fixtures F1 and F2 shall be established through the application's normal password creation and change workflows.

## 11. Environment Preparation Procedure

The following sequence establishes the test environment for a reproducible test execution cycle:

1. Create a separate Git worktree at the approved baseline commit.
2. Verify the commit hash and working tree status.
3. Verify the active AVR toolchain versions and paths.
4. Import both ECU projects into an isolated Eclipse workspace.
5. Confirm the ATmega32 target and 8 MHz clock frequency.
6. Clean and build both ECU projects.
7. Record compilation results and warnings.
8. Copy the newly generated ELF files into the isolated simulation directory.
9. Generate and verify SHA-256 checksums.
10. Configure both Proteus microcontrollers using the verified firmware artifacts.
11. Configure the measurement instruments.
12. Prepare the required EEPROM fixture.
13. Perform preliminary startup and idle signal checks.
14. Reverify firmware integrity and source baseline status.
15. Review the setup evidence before formal test execution.

## 12. Setup Evidence Register

I retained the original setup evidence locally under `Evidence/Setup/` in the isolated test execution directory. Repository copies are maintained under [Evidence/Run01/Setup/](Evidence/Run01/Setup/).

| Evidence ID | Filename |
|---|---|
| ENV-001 | [source-commit.txt](Evidence/Run01/Setup/source-commit.txt) |
| ENV-002 | [HMI_ECU_cproject.diff](Evidence/Run01/Setup/HMI_ECU_cproject.diff) |
| ENV-003 | [Eclipse_AVR_Toolchain_Paths.png](Evidence/Run01/Setup/Eclipse_AVR_Toolchain_Paths.png) |
| ENV-004 | [Eclipse_HMI_ECU_Target_Settings.png](Evidence/Run01/Setup/Eclipse_HMI_ECU_Target_Settings.png) |
| ENV-005 | [Eclipse_Control_ECU_Target_Settings.png](Evidence/Run01/Setup/Eclipse_Control_ECU_Target_Settings.png) |
| ENV-006 | [HMI_ECU_Debug_Build.txt](Evidence/Run01/Setup/HMI_ECU_Debug_Build.txt) |
| ENV-007 | [Control_ECU_Debug_Build.txt](Evidence/Run01/Setup/Control_ECU_Debug_Build.txt) |
| ENV-008 | [firmware-sha256.txt](Evidence/Run01/Setup/firmware-sha256.txt) |
| ENV-009 | [Proteus_HMI_ECU_Configuration.png](Evidence/Run01/Setup/Proteus_HMI_ECU_Configuration.png) |
| ENV-010 | [Proteus_Control_ECU_Configuration.png](Evidence/Run01/Setup/Proteus_Control_ECU_Configuration.png) |
| ENV-011 | [Proteus_Startup_Log.png](Evidence/Run01/Setup/Proteus_Startup_Log.png) |
| ENV-012 | [EEPROM_Before_Reset.png](Evidence/Run01/Setup/EEPROM_Before_Reset.png) |
| ENV-013 | [EEPROM_Reset_Confirmation.png](Evidence/Run01/Setup/EEPROM_Reset_Confirmation.png) |
| ENV-014 | [EEPROM_After_Reset.png](Evidence/Run01/Setup/EEPROM_After_Reset.png) |
| ENV-015 | [Initial_System_Startup.png](Evidence/Run01/Setup/Initial_System_Startup.png) |
| ENV-016 | [Oscilloscope_Configuration.png](Evidence/Run01/Setup/Oscilloscope_Configuration.png) |
| ENV-017 | [Logic_Analyser_Configuration.png](Evidence/Run01/Setup/Logic_Analyser_Configuration.png) |
| ENV-018 | [Logic_Analyser_Idle_Capture.png](Evidence/Run01/Setup/Logic_Analyser_Idle_Capture.png) |

All 18 evidence files were copied into the repository. I verified each publication copy against its original using `cmp` before staging, with all 18 comparisons matching.

The firmware checksum manifest references the local `Firmware/` artifacts. The firmware binaries remain outside this evidence publication.

## 13. Known Environment Limitations

The following observations and limitations were identified during environment preparation:

| ID | Observation | Handling |
|---|---|---|
| ENV-L01 | Four compiler warning occurrences | Retained for formal assessment |
| ENV-L02 | Legacy WinAVR toolchain | Fixed toolchain baseline maintained for reproducibility |
| ENV-L03 | Legacy Proteus measurement instruments | Active measurement capabilities to be validated |
| ENV-L04 | Missing ELF source-level debug sections reported by Proteus | Functional testing can proceed; source-level debugging may be limited |
| ENV-L05 | Persistent model data retained between simulations | Required initial state verified before applicable test cases |
| ENV-L06 | Long-duration capture capability not yet verified | Suitable simulation-time measurement method to be validated before timing tests |

These observations are not automatically classified as application defects.

## 14. Final Test Readiness Assessment

| Entry criterion | Status |
|---|---|
| Approved requirements and test documentation available | Met |
| Source baseline identified and verified | Met |
| Development toolchain verified | Met |
| Both firmware builds completed successfully | Met |
| Firmware artifacts verified | Met |
| Proteus environment configured | Met |
| Required initial EEPROM fixture established | Met |
| Measurement instruments configured | Met |
| Preliminary system startup completed | Met |
| Idle signal capture verified | Met |
| Setup evidence collected | Met |
| Active measurement capabilities verified | Pending applicable tests |

The preliminary startup validation confirmed that the LCD displayed the initial password entry prompt and the observed motor and buzzer control signals remained inactive.

I consider the environment ready to begin formal testing, subject to validation of the measurement capabilities before relying on their results for the corresponding test cases.

## 15. Test Execution Status

At the completion of environment preparation, no formal test cases have been executed.

| Metric | Count |
|---|---:|
| Approved requirement groups | 35 |
| Approved test conditions | 162 |
| Approved test cases | 45 |
| Executed test cases | 0 |
| Passed test cases | 0 |
| Failed test cases | 0 |
| Not run | 45 |

Preliminary environment checks are not counted as formal test case results.

## 16. Revision History

| Version | Date | Author | Description |
|---|---|---|---|
| 1.0 | 25 December 2026 | Bahaa Magdy | Initial test environment preparation, baseline verification, fixture preparation and readiness assessment |
| 1.1 | 25 December 2026 | Bahaa Magdy | Added repository evidence links and recorded evidence integrity verification; firmware baseline and test results unchanged |
