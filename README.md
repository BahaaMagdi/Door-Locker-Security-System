# Door Locker Security System

A password-protected door locker built on **two ATmega32 microcontrollers** communicating over **UART**. The system is split into a user-facing **HMI ECU** and a **Control ECU** that handles all processing and decisions, and it is built on a layered architecture (Application / HAL / MCAL) with custom, reusable drivers.

<!-- Replace the src below with the link GitHub gives you when you drag docs/demo.mp4 into the README editor -->
<video src="https://github.com/user-attachments/assets/23459ca9-f73b-4510-8875-02a99a4dbe7e" controls width="100%"></video>





---

## Table of Contents

- [Features](#features)
- [System Architecture](#system-architecture)
- [Hardware](#hardware)
- [Schematic](#schematic)
- [Drivers](#drivers)
- [System Flow](#system-flow)
- [Project Structure](#project-structure)
- [Pin Mapping](#pin-mapping)
- [Motor Speed Note](#motor-speed-note)
- [Reading Motor Speed in Simulation](#reading-motor-speed-in-simulation)
- [Getting Started](#getting-started)
- [Test Scenarios](#test-scenarios)
- [Possible Improvements](#possible-improvements)
- [Author](#author)

---

## Features

- Create a 5-digit system password with confirmation (entry masked with `*` on the LCD)
- Password stored persistently in **external EEPROM** (survives power loss)
- **Open Door**: after a correct password, the motor rotates clockwise for 15 s, holds for 3 s, then rotates anti-clockwise for 15 s, with status messages on the LCD
- **Change Password**: verify the current password, then repeat the password creation flow
- **Security lockout**: after 3 consecutive wrong passwords, the buzzer sounds for 1 minute, an error message is shown, and keypad input is ignored for the whole period
- Clean separation of concerns: the HMI ECU only handles input and display, while the Control ECU handles logic

---

## System Architecture

| ECU | Role | Peripherals |
|-----|------|-------------|
| **HMI_ECU** | Human-machine interface: takes keypad input and displays messages | 2x16 LCD, 4x4 keypad |
| **Control_ECU** | Password checking, door control, alarm | External EEPROM (I2C), DC motor (L293D + Timer0 PWM), buzzer |

The two ECUs exchange data over UART. The HMI ECU sends the entered passwords, and the Control ECU replies with the verification result.

```
        UART
┌───────────────┐ <───────────> ┌──────────────────┐
│    HMI_ECU    │               │   Control_ECU    │
│  LCD + Keypad │               │ EEPROM + Motor + │
│               │               │      Buzzer      │
└───────────────┘               └──────────────────┘
```

Each ECU follows the same layered model:

```
HMI_ECU                              Control_ECU
┌─────────────────────────┐          ┌─────────────────────────────┐
│ Application             │          │ Application                 │
├─────────────────────────┤          ├─────────────────────────────┤
│ HAL: LCD, Keypad        │          │ HAL: Buzzer, EEPROM, DC-Motor│
├─────────────────────────┤          ├─────────────────────────────┤
│ MCAL: GPIO, UART, Timer1│          │ MCAL: GPIO, I2C, UART, Timer1│
└─────────────────────────┘          └─────────────────────────────┘
```

---

## Hardware

- 2x ATmega32 @ 8 MHz
- 2x16 character LCD (LM016L)
- 4x4 keypad
- External EEPROM (M24C16, I2C)
- DC motor driven through an L293D H-bridge (speed set by Timer0 PWM on the enable pin)
- Buzzer
- Virtual oscilloscope (simulation only) probing the PWM signal on the motor driver's enable pin

**Tools:** Eclipse IDE, AVR-GCC, Proteus (simulation)

---

## Schematic

<img width="2020" height="1420" alt="Schematic" src="https://github.com/user-attachments/assets/8c94ee81-2c01-406b-bb21-feb5fa27dcbc" />

---

## Drivers

| Driver | Layer | ECU | Notes |
|--------|-------|-----|-------|
| GPIO | MCAL | Both | Shared driver used in both ECUs |
| UART | MCAL | Both | Initialized with a configuration structure (`UART_ConfigType`: data bits, parity, stop bit, baud rate) |
| I2C (TWI) | MCAL | Control | Initialized with `TWI_ConfigType` (address, bit rate) |
| Timer0 (PWM) | MCAL | Control | Fast PWM on `OC0` (`PB3`) driving the L293D enable pin; the door cycle runs the motor at 50% speed (`DcMotor_Rotate(CW, 50)`) |
| Timer1 | MCAL | Both | Normal and compare modes, interrupt-driven with a callback; configured via `Timer1_ConfigType` |
| LCD | HAL | HMI | 2x16 LCD driver, 8-bit data mode |
| Keypad | HAL | HMI | 4x4 keypad driver |
| DC Motor | HAL | Control | Direction control through the L293D; speed set as a percentage (0 to 100) mapped to the PWM duty cycle |
| EEPROM | HAL | Control | External M24C16 EEPROM over I2C |
| Buzzer | HAL | Control | `Buzzer_init`, `Buzzer_on`, `Buzzer_off`; pin chosen via static configuration |

All initialization functions take a pointer to a configuration structure (post-build style configuration), for example:

```c
void UART_init(const UART_ConfigType *Config_Ptr);
void TWI_init(const TWI_ConfigType *Config_Ptr);
void Timer1_init(const Timer1_ConfigType *Config_Ptr);
```

---

## System Flow

1. **Create password**: enter a 5-digit password, then re-enter it to confirm. If they match, the password is saved to EEPROM. If not, the step repeats.
2. **Main menu** (always displayed):
   ```
   + : Open Door
   - : Change Pass
   ```
3. **Open Door (`+`)**: enter the password. If correct, the door unlocks (15 s CW), holds (3 s), then locks (15 s CCW).
4. **Change Password (`-`)**: enter the current password. If correct, go back to step 1.
5. **Wrong password handling**: the user gets up to 3 consecutive attempts. On the third failure:
   - Buzzer sounds for 1 minute
   - Error message displayed for 1 minute
   - Keypad input is ignored during this time
   - System returns to the main menu

---

## Project Structure

```
Door-Locker-Security-System/
├── HMI_ECU/
│   ├── APP/
│   ├── HAL/            # LCD, Keypad
│   ├── MCAL/           # GPIO, UART, Timer1
│   └── common/         # std_types.h, common_macros.h
├── Control_ECU/
│   ├── APP/
│   ├── HAL/            # Buzzer, DC_Motor, EEPROM
│   ├── MCAL/           # GPIO, I2C, UART, Timer1, PWM (Timer0)
│   └── common/
├── Simulation/         # Proteus project and .hex files
├── docs/               # Screenshots, diagrams, demo GIF
└── README.md
```

---

## Pin Mapping

**HMI_ECU (MC1)**

| Peripheral | Signal | Pin |
|------------|--------|-----|
| LCD (8-bit mode) | D0 to D7 | `PC0` to `PC7` |
| LCD | RS | `PD2` |
| LCD | E | `PD3` |
| LCD | RW | GND |
| Keypad | Rows A to D | `PA0` to `PA3` |
| Keypad | Columns 1 to 4 | `PA4` to `PA7` (10 kΩ pull-up resistors) |
| UART | RXD | `PD0` |
| UART | TXD | `PD1` |

**Control_ECU (MC2)**

| Peripheral | Signal | Pin |
|------------|--------|-----|
| L293D (DC motor) | IN1 | `PA0` |
| L293D (DC motor) | IN2 | `PA1` |
| L293D (DC motor) | EN1 | `PB3 (OC0)`, Timer0 PWM |
| M24C16 EEPROM | SCL | `PC0` (10 kΩ pull-up) |
| M24C16 EEPROM | SDA | `PC1` (10 kΩ pull-up) |
| Buzzer | Signal | `PC6` (through a 330 Ω resistor) |
| UART | RXD | `PD0` |
| UART | TXD | `PD1` |

**ECU-to-ECU UART link (cross-connected):** HMI `PD1 (TXD)` to Control `PD0 (RXD)`, and HMI `PD0 (RXD)` to Control `PD1 (TXD)`.

---

## Motor Speed Note

The assignment specifies maximum motor speed. This project runs the door cycle at **50% speed** instead, because at full speed the Proteus motor animation is too fast to follow and the rotation direction can't be seen. Setting the speed argument of `DcMotor_Rotate` to `100` restores the specified full-speed behavior.

---

## Reading Motor Speed in Simulation

The simulation uses a simple DC motor model, which has no RPM or speed readout. To check the speed setting, a digital oscilloscope (channel A) is connected to the L293D EN1 pin (`PB3/OC0`), which carries the PWM signal that controls the motor. The duty cycle of this waveform is the speed: at 50% speed the signal is high for half of each period, and at 100% it stays high.

---

## Getting Started

### Run in simulation
1. Open the Proteus project in `Simulation/`.
2. Load `HMI_ECU.hex` into the first ATmega32 and `Control_ECU.hex` into the second.
3. Set both MCU clock frequencies to **8 MHz**.
4. Start the simulation.

### Build from source
1. Import each ECU folder into Eclipse as a separate AVR C project.
2. Set the target MCU to `atmega32` and `F_CPU` to `8000000`.
3. Build to generate the `.hex` files.

---

## Test Scenarios

The table below lists every test scenario with its expected result. The full breakdown of each test case, including preconditions, step-by-step instructions, and result tracking, is in [docs/test-cases.md](docs/test-cases.md).

| ID | Scenario | Expected result |
|----|----------|-----------------|
| TC-01 | Create password with matching entries | Password saved, main menu shown |
| TC-02 | Create password with mismatching entries | Creation flow repeats |
| TC-03 | Create password with mismatching entries three times in a row | Password creation is invalid, the LCD shows "ERROR INVALID MATCH", and the keypad stays locked until the system is restarted |
| TC-04 | Type password digits | One `*` appears per digit and the digits are never shown |
| TC-05 | Open door with correct password | Door unlocks, holds, then locks, with LCD messages |
| TC-06 | Open door with wrong password, then correct on retry | Door opens on the successful attempt |
| TC-07 | Open door with two wrong passwords, correct on the third | Door opens on the last allowed attempt, with no buzzer |
| TC-08 | Open door with three consecutive wrong passwords | Buzzer on for 1 min, error shown, keypad locked, then back to the main menu |
| TC-09 | Two wrong attempts, one success, then wrong attempts again | The attempt counter resets after the success |
| TC-10 | Press keys during the 1-minute lockout | No input is accepted |
| TC-11 | Wait for the lockout to end | Buzzer turns off after about 60 s and the main menu returns |
| TC-12 | Enter the correct password right after a lockout | Door opens normally |
| TC-13 | Change password with correct current password | New password creation flow starts |
| TC-14 | Change password: wrong current password, then correct on retry | Creation flow starts on the successful attempt |
| TC-15 | Change password with three consecutive wrong passwords | Buzzer on for 1 min, error shown, keypad locked, then back to the main menu |
| TC-16 | Open door with the old password after a change | Old password is rejected |
| TC-17 | Open door with the new password after a change | Door opens |
| TC-18 | Change password with mismatching new entries | Creation flow repeats (whether the old password stays valid is recorded in the test document) |
| TC-19 | Time a full door cycle | About 15 s clockwise, 3 s hold, about 15 s anticlockwise, with the right LCD message in each phase |
| TC-20 | Check motor direction during the cycle | Motor animation turns CW while unlocking and CCW while locking |
| TC-21 | Press keys other than `+` or `-` at the main menu | Keys are ignored and the menu stays displayed |
| TC-22 | Press non-digit keys while entering a password | Actual behavior is recorded in the test document |
| TC-23 | Press Enter before five digits are entered | Actual behavior is recorded in the test document |
| TC-24 | Reset both microcontrollers after setting a password | Password remains stored in the EEPROM (firmware behavior after reset is recorded in the test document) |

---

## Possible Improvements

- Store a hash of the password instead of plain digits
- Add increasing lockout time after repeated failed lockouts
- Add a door-position sensor in place of timed motor rotation
- Add an automated test layer for driver logic (for example, with CUnit)

---

## Author

**Bahaa Magdy**
Mechatronics Engineer | Embedded Systems and Software Testing

[LinkedIn](https://www.linkedin.com/in/eng-bahaa-magdy) | [GitHub](https://github.com/BahaaMagdi)

*Built as the final project of the Edges full embedded diploma.*
