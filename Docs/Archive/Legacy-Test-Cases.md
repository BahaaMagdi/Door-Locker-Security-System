# Test Cases: Door Locker Security System

> **Status: Superseded — Historical Reference Only**
>
> This document contains the 24 preliminary test cases
> developed before the formal QA process.
>
> It is retained for historical reference and is not the
> acceptance or execution baseline for the current QA cycle.
>
> Refer to the [approved Test Cases](../../QA/Test-Cases.md)
> for the current test suite.

Manual test cases for the two-ECU Door Locker Security System, run in the Proteus simulation.

Visual evidence for the main flows (password creation, door cycle, lockout) is shown in the demo GIF in the [README](../../README.md).

## Test Environment

| Item | Value |
|------|-------|
| Simulator | Proteus |
| Hardware under test | 2x ATmega32 @ 8 MHz (HMI_ECU and Control_ECU) |
| Peripherals | 2x16 LCD, 4x4 keypad, M24C16 EEPROM, L293D with DC motor, buzzer |
| Firmware | Latest build of both ECUs |

## Conventions

- **Valid password:** `12345` (the password set at the start of each test, unless stated otherwise)
- **Wrong password:** `54321`
- **[Enter]:** the keypad key your firmware uses to confirm an entry
- **Menu:** the main screen showing `+ : Open Door` and `- : Change Pass`
- **Status values:** `Not run`, `Pass`, `Fail`, `Blocked`


---

## 1. Password Creation

| ID | Title | Preconditions | Steps | Expected Result | Actual Result | Status |
|----|-------|---------------|-------|-----------------|---------------|--------|
| TC-01 | Create password with matching entries | System freshly started, no password set | 1. Enter `12345`, press [Enter]<br>2. Re-enter `12345`, press [Enter] | Password is saved and the menu is shown | | Not run |
| TC-02 | Create password with mismatching entries | System freshly started | 1. Enter `12345`, press [Enter]<br>2. Re-enter `11111`, press [Enter] | Creation flow repeats from the first prompt | | Not run |
| TC-03 | Three consecutive mismatching creations | System freshly started | 1. Repeat the mismatching entry from TC-02 three times in a row | Password creation is invalid, the LCD shows "ERROR INVALID MATCH", and the keypad stays locked until the system is restarted | | Not run |
| TC-04 | Password digits are masked | System freshly started | 1. Type the five digits of a password | One `*` appears per digit, and the digits themselves are never shown | | Not run |

## 2. Open Door

| ID | Title | Preconditions | Steps | Expected Result | Actual Result | Status |
|----|-------|---------------|-------|-----------------|---------------|--------|
| TC-05 | Open door with correct password | Password `12345` set, Menu shown | 1. Press `+`<br>2. Enter `12345`, press [Enter] | "Door is Unlocking" shown while the motor turns CW, a hold pause, then "Door is Locking" while the motor turns CCW, then the Menu returns | | Not run |
| TC-06 | Wrong password, then correct on retry | Password `12345` set, Menu shown | 1. Press `+`<br>2. Enter `54321`, press [Enter]<br>3. Enter `12345` when asked again, press [Enter] | Door opens on the second attempt, with no buzzer | | Not run |
| TC-07 | Two wrong passwords, correct on the third | Password `12345` set, Menu shown | 1. Press `+`<br>2. Enter `54321` twice (pressing [Enter] each time)<br>3. Enter `12345`, press [Enter] | Door opens on the third attempt, with no buzzer or lockout | | Not run |
| TC-08 | Three consecutive wrong passwords (open door) | Password `12345` set, Menu shown | 1. Press `+`<br>2. Enter `54321` three times (pressing [Enter] each time) | Buzzer sounds for 1 minute, an error is shown, the keypad is locked, then the Menu returns | | Not run |
| TC-09 | Attempt counter resets after a success | Password `12345` set, Menu shown | 1. Press `+`, enter `54321` twice (two failures)<br>2. Enter `12345` (success, door cycle completes)<br>3. Press `+`, enter `54321` twice again | After the success the counter restarts, so the next two wrong entries do not trigger the lockout | | Not run |

## 3. Lockout Behavior

| ID | Title | Preconditions | Steps | Expected Result | Actual Result | Status |
|----|-------|---------------|-------|-----------------|---------------|--------|
| TC-10 | Keys are ignored during lockout | Lockout active (see TC-08) | 1. Press digits, `+`, `-` and [Enter] during the lockout | No input is accepted and nothing changes on the LCD | | Not run |
| TC-11 | Lockout ends after about 1 minute | Lockout active | 1. Time the lockout with a stopwatch | Buzzer turns off after about 60 seconds and the Menu returns | | Not run |
| TC-12 | Correct password right after a lockout | Lockout just ended | 1. Press `+`<br>2. Enter `12345`, press [Enter] | Door opens normally | | Not run |

## 4. Change Password

| ID | Title | Preconditions | Steps | Expected Result | Actual Result | Status |
|----|-------|---------------|-------|-----------------|---------------|--------|
| TC-13 | Change password with correct current password | Password `12345` set, Menu shown | 1. Press `-`<br>2. Enter `12345`, press [Enter] | Password creation flow starts | | Not run |
| TC-14 | Wrong current password, then correct on retry | Password `12345` set, Menu shown | 1. Press `-`<br>2. Enter `54321`, press [Enter]<br>3. Enter `12345` when asked again | Password creation flow starts on the successful attempt | | Not run |
| TC-15 | Three consecutive wrong passwords (change password) | Password `12345` set, Menu shown | 1. Press `-`<br>2. Enter `54321` three times | Buzzer sounds for 1 minute, an error is shown, the keypad is locked, then the Menu returns | | Not run |
| TC-16 | Old password is rejected after a change | Password changed from `12345` to `67890` | 1. Press `+`<br>2. Enter `12345` | Password is rejected | | Not run |
| TC-17 | New password opens the door | Password changed from `12345` to `67890` | 1. Press `+`<br>2. Enter `67890` | Door opens | | Not run |
| TC-18 | Mismatching new passwords keep the old one *(verify)* | Password `12345` set, change flow reached | 1. Enter a new password `67890`<br>2. Confirm with a different value `11111`<br>3. Cancel out of the repeat flow if possible, or complete it, then try to open the door with `12345` | Creation flow repeats. Record whether the old password `12345` still works afterwards | | Not run |

## 5. Door Motor

| ID | Title | Preconditions | Steps | Expected Result | Actual Result | Status |
|----|-------|---------------|-------|-----------------|---------------|--------|
| TC-19 | Door cycle timing | Password set, Menu shown | 1. Open the door with the valid password<br>2. Time each phase with a stopwatch | About 15 s clockwise, 3 s hold, about 15 s anticlockwise, with the correct LCD message in each phase | | Not run |
| TC-20 | Motor direction | Password set, Menu shown | 1. Open the door and watch the motor animation in Proteus | Motor turns CW while unlocking and CCW while locking (the motor model has no direction or RPM readout) | | Not run |

## 6. Input Handling

| ID | Title | Preconditions | Steps | Expected Result | Actual Result | Status |
|----|-------|---------------|-------|-----------------|---------------|--------|
| TC-21 | Other keys at the Menu | Menu shown | 1. Press digit keys and other keys that are not `+` or `-` | Keys are ignored and the Menu stays displayed *(verify)* | | Not run |
| TC-22 | Non-digit keys while entering a password | Password entry screen shown | 1. Press operator keys (for example `+` or `-`) in the middle of typing digits | Record the behavior: ignored, or counted as part of the password *(verify)* | | Not run |
| TC-23 | [Enter] before five digits | Password entry screen shown | 1. Type only 2 or 3 digits<br>2. Press [Enter] | Record the behavior: ignored, rejected, or processed as a short password *(verify)* | | Not run |

## 7. Persistence

| ID | Title | Preconditions | Steps | Expected Result | Actual Result | Status |
|----|-------|---------------|-------|-----------------|---------------|--------|
| TC-24 | Password stored in EEPROM survives a reset *(verify)* | Password `12345` set and used successfully | 1. Reset both microcontrollers (do not stop the Proteus simulation)<br>2. Observe the first screen<br>3. If a password prompt for opening is reachable, enter `12345` | The EEPROM still holds the password. Record whether the firmware asks to create a new password after a reset or uses the stored one | | Not run |

---

## Summary

| Area | Test cases | Passed | Failed | Not run |
|------|-----------|--------|--------|---------|
| Password creation | 4 | | | 4 |
| Open door | 5 | | | 5 |
| Lockout behavior | 3 | | | 3 |
| Change password | 6 | | | 6 |
| Door motor | 2 | | | 2 |
| Input handling | 3 | | | 3 |
| Persistence | 1 | | | 1 |
| **Total** | **24** | | | **24** |

## Defects Found

Record any defects found during testing here.

| ID | Related test | Description | Severity | Status |
|----|--------------|-------------|----------|--------|
| | | | | |
