# Requirements Traceability Matrix (RTM)
## Door Locker Security System

## 1. Document Information

| Item | Description |
|---|---|
| Project | Door Locker Security System |
| Document | Requirements Traceability Matrix |
| Document ID | RTM-DLSS-001 |
| Author | Bahaa Magdy |
| Version | 1.0 |
| Date | 25 December 2026 |
| Status | Approved |
| Requirements baseline | [Requirements.md](Requirements.md), v1.2 |
| Test plan baseline | [Test-Plan.md](Test-Plan.md), v1.2 |
| Test conditions baseline | [Test-Conditions.md](Test-Conditions.md), v1.0 |
| Test cases baseline | [Test-Cases.md](Test-Cases.md), v1.0 |
| QA documentation snapshot | `ea105e0b5d6725b4a1bcc085df765966799fb59f` |
| Initial firmware baseline (per test plan) | `0c13cf141a5ca41d58840eb3ece71b31a1ca0d39` |

## 2. Purpose

I use this Requirements Traceability Matrix to maintain traceability between the approved educational project requirements, the identified test conditions, the designed test cases and the verification evidence collected during testing.

The matrix provides:

- Forward traceability from each requirement group to its individual test conditions and associated test cases.
- Reverse traceability from each test case to the approved conditions and requirements it verifies.
- Visibility of planned coverage, verification progress, evidence and related defects.
- A basis for change-impact analysis, confirmation testing and regression testing.

The matrix covers all 35 approved requirement groups (34 groups from the instructor's specification and the supplementary requirement FR-19), 162 test conditions and 45 test case specifications. The v1.2 requirements and test plan are editorial revisions of v1.1; all technical criteria used to design Test-Conditions.md v1.0 remain unchanged.

## 3. Traceability and Status Conventions

### 3.1 Identifiers and mapping

| Identifier | Example | Meaning |
|---|---|---|
| Requirement group | FR-14 | Approved requirement in Requirements.md |
| Test condition | COND-FR-14c | Individually testable condition in Test-Conditions.md |
| Test case | TC-039 | Detailed static or dynamic test specification in Test-Cases.md |

Every condition has exactly one parent requirement group. A condition may be linked to multiple cases, and a case may verify multiple conditions from one or more requirement groups. The case IDs below link directly to the corresponding published test specifications. The condition descriptions and identifiers are taken from the approved condition baseline.

The mapping was derived from the requirement and test condition fields in each detailed test case, rather than inferred from test case titles. Each condition-to-case relationship appears in both the forward and reverse views.

### 3.2 Verification status

Test case execution statuses retain the definitions in Test-Plan.md and Test-Cases.md: **Not Run**, **Pass**, **Fail**, and **Blocked**.

The condition and requirement group status represents verification against the approved requirement, not simply the aggregate result of a linked test case.

| Verification status | Definition |
|---|---|
| Not Verified | Verification evidence is pending; no definitive conformance verdict has been recorded. |
| Verified | All applicable mandatory verification criteria have been satisfactorily demonstrated by recorded evidence. |
| Nonconforming | Recorded verification evidence demonstrates that one or more mandatory criteria are not satisfied. |
| Blocked | A prerequisite, evidence limitation or other obstacle prevents a valid verification verdict, with no independently established nonconformity for that item. |

I will determine condition-level results from the relevant step and variant observations. A failed test case does not automatically mean that every condition linked to it has failed, and a passed case does not establish complete verification of a condition when other applicable checks remain outstanding.

A requirement group is fully verified only when all its mandatory conditions are satisfactorily verified. If a condition is nonconforming, the requirement group is nonconforming; if no nonconformity is established but a mandatory condition is blocked, record the group as Blocked. Otherwise, if verification remains pending, the group is Not Verified.

All 45 test case specifications currently have status Not Run. No condition or requirement group has been assigned a verification verdict in this initial design baseline. The symbol “—” in the evidence/defect reference column means no reference has been assigned in this matrix, not that defects are absent. Existing static review findings will be linked separately when documented; they must not be represented as dynamically reproduced defects.

## 4. Requirement Group Mapping

This summary provides an index of all 35 requirement groups, the number of conditions mapped and the distinct associated cases. Source page numbers refer to the original instructor specification; FR-19 originates from project clarification CLR-02.

| Requirement | Requirement group | Source | Conditions mapped | Planned test cases | Verification status |
|---|---|---|---:|---|---|
| `SYS-01` | Microcontrollers | Page 1 | 3/3 | [TC-001](Test-Cases.md#tc-001) | Not Verified |
| `SYS-02` | Layered architecture | Page 1 | 3/3 | [TC-002](Test-Cases.md#tc-002) | Not Verified |
| `SYS-03` | HMI ECU | Pages 1–2 | 4/4 | [TC-002](Test-Cases.md#tc-002), [TC-003](Test-Cases.md#tc-003), [TC-009](Test-Cases.md#tc-009), [TC-012](Test-Cases.md#tc-012), [TC-013](Test-Cases.md#tc-013), [TC-023](Test-Cases.md#tc-023), [TC-032](Test-Cases.md#tc-032) | Not Verified |
| `SYS-04` | Control ECU | Pages 1–2 | 5/5 | [TC-002](Test-Cases.md#tc-002), [TC-024](Test-Cases.md#tc-024), [TC-031](Test-Cases.md#tc-031), [TC-032](Test-Cases.md#tc-032), [TC-039](Test-Cases.md#tc-039) | Not Verified |
| `FR-01` | Password creation | Page 2 | 7/7 | [TC-023](Test-Cases.md#tc-023), [TC-025](Test-Cases.md#tc-025), [TC-026](Test-Cases.md#tc-026), [TC-027](Test-Cases.md#tc-027), [TC-028](Test-Cases.md#tc-028), [TC-036](Test-Cases.md#tc-036) | Not Verified |
| `FR-02` | Password masking | Page 2 | 3/3 | [TC-023](Test-Cases.md#tc-023) | Not Verified |
| `FR-03` | Password submission | Page 2 | 4/4 | [TC-023](Test-Cases.md#tc-023), [TC-024](Test-Cases.md#tc-024), [TC-025](Test-Cases.md#tc-025) | Not Verified |
| `FR-04` | Matching passwords | Page 3 | 4/4 | [TC-023](Test-Cases.md#tc-023), [TC-024](Test-Cases.md#tc-024), [TC-025](Test-Cases.md#tc-025), [TC-029](Test-Cases.md#tc-029), [TC-035](Test-Cases.md#tc-035) | Not Verified |
| `FR-05` | Mismatched passwords | Page 3 | 4/4 | [TC-029](Test-Cases.md#tc-029), [TC-035](Test-Cases.md#tc-035) | Not Verified |
| `FR-06` | Main menu | Page 3 | 4/4 | [TC-023](Test-Cases.md#tc-023), [TC-030](Test-Cases.md#tc-030) | Not Verified |
| `FR-07` | Open Door authentication | Page 3 | 5/5 | [TC-031](Test-Cases.md#tc-031), [TC-038](Test-Cases.md#tc-038) | Not Verified |
| `FR-08` | Unlocking | Page 3 | 2/2 | [TC-032](Test-Cases.md#tc-032) | Not Verified |
| `FR-09` | Holding | Page 3 | 2/2 | [TC-032](Test-Cases.md#tc-032) | Not Verified |
| `FR-10` | Locking | Page 3 | 3/3 | [TC-032](Test-Cases.md#tc-032) | Not Verified |
| `FR-11` | LCD status messages | Page 3 | 4/4 | [TC-032](Test-Cases.md#tc-032) | Not Verified |
| `FR-12` | Change Password authentication | Page 4 | 3/3 | [TC-034](Test-Cases.md#tc-034), [TC-038](Test-Cases.md#tc-038) | Not Verified |
| `FR-13` | Password modification | Page 4 | 7/7 | [TC-034](Test-Cases.md#tc-034), [TC-035](Test-Cases.md#tc-035), [TC-036](Test-Cases.md#tc-036), [TC-037](Test-Cases.md#tc-037), [TC-045](Test-Cases.md#tc-045) | Not Verified |
| `FR-14` | Maximum incorrect attempts | Pages 4–5 | 6/6 | [TC-038](Test-Cases.md#tc-038), [TC-039](Test-Cases.md#tc-039), [TC-042](Test-Cases.md#tc-042) | Not Verified |
| `FR-15` | Buzzer activation | Page 5 | 3/3 | [TC-038](Test-Cases.md#tc-038), [TC-039](Test-Cases.md#tc-039) | Not Verified |
| `FR-16` | Error message | Page 5 | 3/3 | [TC-039](Test-Cases.md#tc-039) | Not Verified |
| `FR-17` | Keypad lockout | Page 5 | 3/3 | [TC-040](Test-Cases.md#tc-040) | Not Verified |
| `FR-18` | Lockout recovery | Page 5 | 4/4 | [TC-041](Test-Cases.md#tc-041) | Not Verified |
| `FR-19` | Password persistence | Project clarification CLR-02 | 6/6 | [TC-023](Test-Cases.md#tc-023), [TC-043](Test-Cases.md#tc-043), [TC-044](Test-Cases.md#tc-044), [TC-045](Test-Cases.md#tc-045) | Not Verified |
| `DRV-01` | GPIO | Page 6 | 4/4 | [TC-005](Test-Cases.md#tc-005), [TC-006](Test-Cases.md#tc-006), [TC-011](Test-Cases.md#tc-011) | Not Verified |
| `DRV-02` | LCD | Page 6 | 6/6 | [TC-003](Test-Cases.md#tc-003), [TC-006](Test-Cases.md#tc-006), [TC-012](Test-Cases.md#tc-012) | Not Verified |
| `DRV-03` | Keypad | Page 6 | 4/4 | [TC-003](Test-Cases.md#tc-003), [TC-013](Test-Cases.md#tc-013) | Not Verified |
| `DRV-04` | DC motor | Page 6 | 8/8 | [TC-004](Test-Cases.md#tc-004), [TC-006](Test-Cases.md#tc-006), [TC-014](Test-Cases.md#tc-014), [TC-015](Test-Cases.md#tc-015), [TC-033](Test-Cases.md#tc-033) | Not Verified |
| `DRV-05` | EEPROM | Page 6 | 6/6 | [TC-004](Test-Cases.md#tc-004), [TC-006](Test-Cases.md#tc-006), [TC-016](Test-Cases.md#tc-016) | Not Verified |
| `DRV-06` | I2C | Pages 6–7 | 6/6 | [TC-006](Test-Cases.md#tc-006), [TC-007](Test-Cases.md#tc-007), [TC-016](Test-Cases.md#tc-016), [TC-017](Test-Cases.md#tc-017) | Not Verified |
| `DRV-07` | UART | Page 7 | 7/7 | [TC-005](Test-Cases.md#tc-005), [TC-006](Test-Cases.md#tc-006), [TC-008](Test-Cases.md#tc-008), [TC-018](Test-Cases.md#tc-018) | Not Verified |
| `DRV-08` | Timer1 configuration | Pages 7–8 | 6/6 | [TC-005](Test-Cases.md#tc-005), [TC-009](Test-Cases.md#tc-009), [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020), [TC-032](Test-Cases.md#tc-032) | Not Verified |
| `DRV-09` | Timer1 interrupts | Page 8 | 5/5 | [TC-009](Test-Cases.md#tc-009), [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified |
| `DRV-10` | Timer1 modes | Page 8 | 4/4 | [TC-009](Test-Cases.md#tc-009), [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified |
| `DRV-11` | Timer1 interfaces | Page 8 | 7/7 | [TC-009](Test-Cases.md#tc-009), [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020), [TC-021](Test-Cases.md#tc-021) | Not Verified |
| `DRV-12` | Buzzer | Page 9 | 7/7 | [TC-004](Test-Cases.md#tc-004), [TC-010](Test-Cases.md#tc-010), [TC-022](Test-Cases.md#tc-022) | Not Verified |

## 5. Detailed Condition-Level Traceability

This section contains one row for every approved test condition. The test case links identify the planned verification activities; the verification status and evidence/defect references will be maintained as verification progresses.

### 5.1 System requirements

| Requirement | Test condition ID | Testable condition | Planned test cases | Verification status | Evidence / defect references |
|---|---|---|---|---|---|
| `SYS-01` | `COND-SYS-01a` | Presence of two ATmega32 microcontrollers | [TC-001](Test-Cases.md#tc-001) | Not Verified | — |
| `SYS-01` | `COND-SYS-01b` | configuration of both microcontrollers at 8 MHz | [TC-001](Test-Cases.md#tc-001) | Not Verified | — |
| `SYS-01` | `COND-SYS-01c` | consistency between firmware clock configuration and simulation settings. | [TC-001](Test-Cases.md#tc-001) | Not Verified | — |
| `SYS-02` | `COND-SYS-02a` | Application, HAL and MCAL layers in the HMI ECU | [TC-002](Test-Cases.md#tc-002) | Not Verified | — |
| `SYS-02` | `COND-SYS-02b` | Application, HAL and MCAL layers in the Control ECU | [TC-002](Test-Cases.md#tc-002) | Not Verified | — |
| `SYS-02` | `COND-SYS-02c` | separation of responsibilities between layers. | [TC-002](Test-Cases.md#tc-002) | Not Verified | — |
| `SYS-03` | `COND-SYS-03a` | User input through a 4×4 keypad | [TC-003](Test-Cases.md#tc-003), [TC-013](Test-Cases.md#tc-013), [TC-023](Test-Cases.md#tc-023) | Not Verified | — |
| `SYS-03` | `COND-SYS-03b` | user interaction through a 2×16 LCD | [TC-003](Test-Cases.md#tc-003), [TC-012](Test-Cases.md#tc-012), [TC-023](Test-Cases.md#tc-023) | Not Verified | — |
| `SYS-03` | `COND-SYS-03c` | HMI control of display timing | [TC-009](Test-Cases.md#tc-009), [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `SYS-03` | `COND-SYS-03d` | separation of user interaction from system decision-making. | [TC-002](Test-Cases.md#tc-002) | Not Verified | — |
| `SYS-04` | `COND-SYS-04a` | Password verification by the Control ECU | [TC-002](Test-Cases.md#tc-002), [TC-031](Test-Cases.md#tc-031) | Not Verified | — |
| `SYS-04` | `COND-SYS-04b` | EEPROM storage and retrieval | [TC-002](Test-Cases.md#tc-002), [TC-024](Test-Cases.md#tc-024) | Not Verified | — |
| `SYS-04` | `COND-SYS-04c` | motor operation control | [TC-002](Test-Cases.md#tc-002), [TC-031](Test-Cases.md#tc-031), [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `SYS-04` | `COND-SYS-04d` | alarm activation control | [TC-002](Test-Cases.md#tc-002), [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `SYS-04` | `COND-SYS-04e` | system decision-making by the Control ECU. | [TC-002](Test-Cases.md#tc-002) | Not Verified | — |

### 5.2 Functional requirements

| Requirement | Test condition ID | Testable condition | Planned test cases | Verification status | Evidence / defect references |
|---|---|---|---|---|---|
| `FR-01` | `COND-FR-01a` | Password creation prompt | [TC-023](Test-Cases.md#tc-023) | Not Verified | — |
| `FR-01` | `COND-FR-01b` | password confirmation prompt | [TC-023](Test-Cases.md#tc-023) | Not Verified | — |
| `FR-01` | `COND-FR-01c` | acceptance of exactly five numeric digits | [TC-023](Test-Cases.md#tc-023), [TC-028](Test-Cases.md#tc-028) | Not Verified | — |
| `FR-01` | `COND-FR-01d` | handling of fewer than five digits | [TC-025](Test-Cases.md#tc-025), [TC-036](Test-Cases.md#tc-036) | Not Verified | — |
| `FR-01` | `COND-FR-01e` | handling of additional digits beyond five | [TC-026](Test-Cases.md#tc-026), [TC-036](Test-Cases.md#tc-036) | Not Verified | — |
| `FR-01` | `COND-FR-01f` | handling of non-numeric keypad keys without including them as password digits | [TC-027](Test-Cases.md#tc-027), [TC-036](Test-Cases.md#tc-036) | Not Verified | — |
| `FR-01` | `COND-FR-01g` | acceptance of passwords containing leading zeros and digits 0–9. | [TC-028](Test-Cases.md#tc-028) | Not Verified | — |
| `FR-02` | `COND-FR-02a` | One asterisk displayed per digit during creation | [TC-023](Test-Cases.md#tc-023) | Not Verified | — |
| `FR-02` | `COND-FR-02b` | one asterisk displayed per digit during confirmation | [TC-023](Test-Cases.md#tc-023) | Not Verified | — |
| `FR-02` | `COND-FR-02c` | actual password digits not displayed during creation or confirmation. | [TC-023](Test-Cases.md#tc-023) | Not Verified | — |
| `FR-03` | `COND-FR-03a` | Submission using the designated confirmation key | [TC-023](Test-Cases.md#tc-023), [TC-024](Test-Cases.md#tc-024) | Not Verified | — |
| `FR-03` | `COND-FR-03b` | password submission behavior before confirmation | [TC-023](Test-Cases.md#tc-023), [TC-024](Test-Cases.md#tc-024), [TC-025](Test-Cases.md#tc-025) | Not Verified | — |
| `FR-03` | `COND-FR-03c` | UART transmission of submitted password entries | [TC-024](Test-Cases.md#tc-024) | Not Verified | — |
| `FR-03` | `COND-FR-03d` | integrity of password data received by the Control ECU. | [TC-024](Test-Cases.md#tc-024) | Not Verified | — |
| `FR-04` | `COND-FR-04a` | Comparison of identical password entries | [TC-023](Test-Cases.md#tc-023), [TC-024](Test-Cases.md#tc-024) | Not Verified | — |
| `FR-04` | `COND-FR-04b` | EEPROM storage following a successful match | [TC-024](Test-Cases.md#tc-024) | Not Verified | — |
| `FR-04` | `COND-FR-04c` | prevention of storing an unconfirmed or mismatched password | [TC-024](Test-Cases.md#tc-024), [TC-025](Test-Cases.md#tc-025), [TC-029](Test-Cases.md#tc-029), [TC-035](Test-Cases.md#tc-035) | Not Verified | — |
| `FR-04` | `COND-FR-04d` | transition to the main menu after successful initialization. | [TC-023](Test-Cases.md#tc-023) | Not Verified | — |
| `FR-05` | `COND-FR-05a` | Detection of mismatched password entries | [TC-029](Test-Cases.md#tc-029), [TC-035](Test-Cases.md#tc-035) | Not Verified | — |
| `FR-05` | `COND-FR-05b` | return to password creation following a mismatch | [TC-029](Test-Cases.md#tc-029), [TC-035](Test-Cases.md#tc-035) | Not Verified | — |
| `FR-05` | `COND-FR-05c` | repeated password confirmation mismatches | [TC-029](Test-Cases.md#tc-029) | Not Verified | — |
| `FR-05` | `COND-FR-05d` | successful password creation following previous mismatches. | [TC-029](Test-Cases.md#tc-029) | Not Verified | — |
| `FR-06` | `COND-FR-06a` | Display of the Open Door (+) option | [TC-023](Test-Cases.md#tc-023), [TC-030](Test-Cases.md#tc-030) | Not Verified | — |
| `FR-06` | `COND-FR-06b` | display of the Change Password (-) option | [TC-023](Test-Cases.md#tc-023), [TC-030](Test-Cases.md#tc-030) | Not Verified | — |
| `FR-06` | `COND-FR-06c` | correct operation selection using each designated key | [TC-030](Test-Cases.md#tc-030) | Not Verified | — |
| `FR-06` | `COND-FR-06d` | handling of unrelated keypad input while awaiting operation selection. | [TC-030](Test-Cases.md#tc-030) | Not Verified | — |
| `FR-07` | `COND-FR-07a` | Current password requested after selecting Open Door | [TC-031](Test-Cases.md#tc-031) | Not Verified | — |
| `FR-07` | `COND-FR-07b` | password transmission through UART | [TC-031](Test-Cases.md#tc-031) | Not Verified | — |
| `FR-07` | `COND-FR-07c` | stored password retrieved from EEPROM | [TC-031](Test-Cases.md#tc-031) | Not Verified | — |
| `FR-07` | `COND-FR-07d` | authorization following a correct password | [TC-031](Test-Cases.md#tc-031) | Not Verified | — |
| `FR-07` | `COND-FR-07e` | prevention of motor operation following an incorrect password. | [TC-038](Test-Cases.md#tc-038) | Not Verified | — |
| `FR-08` | `COND-FR-08a` | Clockwise motor rotation following successful authentication | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-08` | `COND-FR-08b` | unlocking duration within 14.5–15.5 s. | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-09` | `COND-FR-09a` | Motor remains stationary following the unlocking phase | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-09` | `COND-FR-09b` | holding duration within 2.5–3.5 s. | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-10` | `COND-FR-10a` | Anticlockwise motor rotation following the holding phase | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-10` | `COND-FR-10b` | locking duration within 14.5–15.5 s | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-10` | `COND-FR-10c` | motor stops after completion of the locking phase. | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-11` | `COND-FR-11a` | Unlocking message displayed during clockwise rotation | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-11` | `COND-FR-11b` | locking message displayed during anticlockwise rotation | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-11` | `COND-FR-11c` | synchronization between LCD messages and motor operation | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-11` | `COND-FR-11d` | readable messages that fit the 2×16 LCD. | [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `FR-12` | `COND-FR-12a` | Existing password requested after selecting Change Password | [TC-034](Test-Cases.md#tc-034) | Not Verified | — |
| `FR-12` | `COND-FR-12b` | access to password modification following successful authentication | [TC-034](Test-Cases.md#tc-034) | Not Verified | — |
| `FR-12` | `COND-FR-12c` | prevention of password modification following incorrect authentication. | [TC-038](Test-Cases.md#tc-038) | Not Verified | — |
| `FR-13` | `COND-FR-13a` | Creation and confirmation of a new five-digit password | [TC-034](Test-Cases.md#tc-034), [TC-036](Test-Cases.md#tc-036) | Not Verified | — |
| `FR-13` | `COND-FR-13b` | masking and submission according to FR-01 through FR-03 | [TC-034](Test-Cases.md#tc-034), [TC-036](Test-Cases.md#tc-036) | Not Verified | — |
| `FR-13` | `COND-FR-13c` | storage of a matching new password | [TC-034](Test-Cases.md#tc-034) | Not Verified | — |
| `FR-13` | `COND-FR-13d` | handling of a mismatch between the new password and its confirmation | [TC-035](Test-Cases.md#tc-035) | Not Verified | — |
| `FR-13` | `COND-FR-13e` | preservation of the previous password until the new password is successfully confirmed | [TC-035](Test-Cases.md#tc-035), [TC-036](Test-Cases.md#tc-036) | Not Verified | — |
| `FR-13` | `COND-FR-13f` | successful authentication using the new password | [TC-037](Test-Cases.md#tc-037), [TC-045](Test-Cases.md#tc-045) | Not Verified | — |
| `FR-13` | `COND-FR-13g` | rejection of the previous password after successful replacement with a different password. | [TC-037](Test-Cases.md#tc-037), [TC-045](Test-Cases.md#tc-045) | Not Verified | — |
| `FR-14` | `COND-FR-14a` | First incorrect authentication attempt | [TC-038](Test-Cases.md#tc-038), [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-14` | `COND-FR-14b` | second consecutive incorrect authentication attempt | [TC-038](Test-Cases.md#tc-038), [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-14` | `COND-FR-14c` | third consecutive incorrect authentication attempt | [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-14` | `COND-FR-14d` | successful authentication on the first, second or third attempt | [TC-038](Test-Cases.md#tc-038) | Not Verified | — |
| `FR-14` | `COND-FR-14e` | reset of the consecutive incorrect attempt count following successful authentication | [TC-042](Test-Cases.md#tc-042) | Not Verified | — |
| `FR-14` | `COND-FR-14f` | application of the attempt limit during both Open Door and Change Password operations. | [TC-038](Test-Cases.md#tc-038), [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-15` | `COND-FR-15a` | Buzzer remains inactive before the lockout threshold | [TC-038](Test-Cases.md#tc-038), [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-15` | `COND-FR-15b` | buzzer activation after the third consecutive incorrect authentication attempt | [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-15` | `COND-FR-15c` | buzzer activation duration within 59–61 s. | [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-16` | `COND-FR-16a` | Error message displayed during security lockout | [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-16` | `COND-FR-16b` | error message displayed for 59–61 s | [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-16` | `COND-FR-16c` | readability and correct meaning of the error message. | [TC-039](Test-Cases.md#tc-039) | Not Verified | — |
| `FR-17` | `COND-FR-17a` | Numeric keypad input ignored during lockout | [TC-040](Test-Cases.md#tc-040) | Not Verified | — |
| `FR-17` | `COND-FR-17b` | Open Door and Change Password commands ignored during lockout | [TC-040](Test-Cases.md#tc-040) | Not Verified | — |
| `FR-17` | `COND-FR-17c` | confirmation key does not authorize an operation during lockout. | [TC-040](Test-Cases.md#tc-040) | Not Verified | — |
| `FR-18` | `COND-FR-18a` | Buzzer deactivation after the lockout period | [TC-041](Test-Cases.md#tc-041) | Not Verified | — |
| `FR-18` | `COND-FR-18b` | return to the main menu | [TC-041](Test-Cases.md#tc-041) | Not Verified | — |
| `FR-18` | `COND-FR-18c` | restoration of keypad interaction | [TC-041](Test-Cases.md#tc-041) | Not Verified | — |
| `FR-18` | `COND-FR-18d` | successful authentication following lockout recovery. | [TC-041](Test-Cases.md#tc-041) | Not Verified | — |
| `FR-19` | `COND-FR-19a` | First-use behavior when no valid initialized password exists in EEPROM | [TC-023](Test-Cases.md#tc-023) | Not Verified | — |
| `FR-19` | `COND-FR-19b` | existing password retained following system restart | [TC-043](Test-Cases.md#tc-043) | Not Verified | — |
| `FR-19` | `COND-FR-19c` | existing password retained following a simulated power cycle that preserves EEPROM contents | [TC-044](Test-Cases.md#tc-044) | Not Verified | — |
| `FR-19` | `COND-FR-19d` | transition directly to the main menu when a valid stored password exists | [TC-043](Test-Cases.md#tc-043), [TC-044](Test-Cases.md#tc-044), [TC-045](Test-Cases.md#tc-045) | Not Verified | — |
| `FR-19` | `COND-FR-19e` | authentication using the retained password | [TC-043](Test-Cases.md#tc-043), [TC-044](Test-Cases.md#tc-044) | Not Verified | — |
| `FR-19` | `COND-FR-19f` | retention of a successfully modified password following restart. | [TC-045](Test-Cases.md#tc-045) | Not Verified | — |

### 5.3 Software driver requirements

| Requirement | Test condition ID | Testable condition | Planned test cases | Verification status | Evidence / defect references |
|---|---|---|---|---|---|
| `DRV-01` | `COND-DRV-01a` | Consistency of GPIO driver implementations between ECUs | [TC-005](Test-Cases.md#tc-005) | Not Verified | — |
| `DRV-01` | `COND-DRV-01b` | alignment with the course driver where reference material is available | [TC-006](Test-Cases.md#tc-006) | Not Verified | — |
| `DRV-01` | `COND-DRV-01c` | correct configuration of representative input and output pins | [TC-011](Test-Cases.md#tc-011) | Not Verified | — |
| `DRV-01` | `COND-DRV-01d` | correct GPIO read and write operations. | [TC-011](Test-Cases.md#tc-011) | Not Verified | — |
| `DRV-02` | `COND-DRV-02a` | Use of a 2×16 LCD | [TC-003](Test-Cases.md#tc-003) | Not Verified | — |
| `DRV-02` | `COND-DRV-02b` | connection to the HMI ECU | [TC-003](Test-Cases.md#tc-003) | Not Verified | — |
| `DRV-02` | `COND-DRV-02c` | support for the selected data mode | [TC-003](Test-Cases.md#tc-003), [TC-012](Test-Cases.md#tc-012) | Not Verified | — |
| `DRV-02` | `COND-DRV-02d` | consistency between configured and connected pins | [TC-003](Test-Cases.md#tc-003) | Not Verified | — |
| `DRV-02` | `COND-DRV-02e` | correct character and message display | [TC-012](Test-Cases.md#tc-012) | Not Verified | — |
| `DRV-02` | `COND-DRV-02f` | alignment with the course implementation where verifiable. | [TC-006](Test-Cases.md#tc-006) | Not Verified | — |
| `DRV-03` | `COND-DRV-03a` | Use of a 4×4 keypad | [TC-003](Test-Cases.md#tc-003) | Not Verified | — |
| `DRV-03` | `COND-DRV-03b` | connection to the HMI ECU | [TC-003](Test-Cases.md#tc-003) | Not Verified | — |
| `DRV-03` | `COND-DRV-03c` | correct detection and mapping of keypad keys | [TC-013](Test-Cases.md#tc-013) | Not Verified | — |
| `DRV-03` | `COND-DRV-03d` | consistency between configured and connected pins. | [TC-003](Test-Cases.md#tc-003) | Not Verified | — |
| `DRV-04` | `COND-DRV-04a` | Alignment with the fan controller driver where verifiable | [TC-006](Test-Cases.md#tc-006) | Not Verified | — |
| `DRV-04` | `COND-DRV-04b` | connection to the Control ECU | [TC-004](Test-Cases.md#tc-004) | Not Verified | — |
| `DRV-04` | `COND-DRV-04c` | correct motor pin configuration | [TC-004](Test-Cases.md#tc-004) | Not Verified | — |
| `DRV-04` | `COND-DRV-04d` | clockwise rotation | [TC-014](Test-Cases.md#tc-014) | Not Verified | — |
| `DRV-04` | `COND-DRV-04e` | anticlockwise rotation | [TC-014](Test-Cases.md#tc-014) | Not Verified | — |
| `DRV-04` | `COND-DRV-04f` | motor stopping | [TC-014](Test-Cases.md#tc-014) | Not Verified | — |
| `DRV-04` | `COND-DRV-04g` | Timer0 PWM speed control | [TC-015](Test-Cases.md#tc-015) | Not Verified | — |
| `DRV-04` | `COND-DRV-04h` | 100% commanded PWM duty cycle during required rotation phases. | [TC-033](Test-Cases.md#tc-033) | Not Verified | — |
| `DRV-05` | `COND-DRV-05a` | Alignment with the course EEPROM driver where verifiable | [TC-006](Test-Cases.md#tc-006) | Not Verified | — |
| `DRV-05` | `COND-DRV-05b` | connection to the Control ECU | [TC-004](Test-Cases.md#tc-004) | Not Verified | — |
| `DRV-05` | `COND-DRV-05c` | communication through I2C | [TC-016](Test-Cases.md#tc-016) | Not Verified | — |
| `DRV-05` | `COND-DRV-05d` | successful data writing | [TC-016](Test-Cases.md#tc-016) | Not Verified | — |
| `DRV-05` | `COND-DRV-05e` | successful data reading | [TC-016](Test-Cases.md#tc-016) | Not Verified | — |
| `DRV-05` | `COND-DRV-05f` | integrity of stored and retrieved data. | [TC-016](Test-Cases.md#tc-016) | Not Verified | — |
| `DRV-06` | `COND-DRV-06a` | Alignment with the course I2C driver where verifiable | [TC-006](Test-Cases.md#tc-006) | Not Verified | — |
| `DRV-06` | `COND-DRV-06b` | correct `TWI_init()` interface | [TC-007](Test-Cases.md#tc-007) | Not Verified | — |
| `DRV-06` | `COND-DRV-06c` | correct configuration structure and field names | [TC-007](Test-Cases.md#tc-007) | Not Verified | — |
| `DRV-06` | `COND-DRV-06d` | valid address and bit-rate data types | [TC-007](Test-Cases.md#tc-007) | Not Verified | — |
| `DRV-06` | `COND-DRV-06e` | correct application of configuration parameters | [TC-017](Test-Cases.md#tc-017) | Not Verified | — |
| `DRV-06` | `COND-DRV-06f` | successful communication with the external EEPROM. | [TC-016](Test-Cases.md#tc-016) | Not Verified | — |
| `DRV-07` | `COND-DRV-07a` | Consistency of UART driver implementations between ECUs | [TC-005](Test-Cases.md#tc-005) | Not Verified | — |
| `DRV-07` | `COND-DRV-07b` | alignment with the course UART driver where verifiable | [TC-006](Test-Cases.md#tc-006) | Not Verified | — |
| `DRV-07` | `COND-DRV-07c` | correct `UART_init()` interface | [TC-008](Test-Cases.md#tc-008) | Not Verified | — |
| `DRV-07` | `COND-DRV-07d` | correct configuration structure, fields and data types | [TC-008](Test-Cases.md#tc-008) | Not Verified | — |
| `DRV-07` | `COND-DRV-07e` | correct baud rate, parity, data bit and stop bit configuration | [TC-018](Test-Cases.md#tc-018) | Not Verified | — |
| `DRV-07` | `COND-DRV-07f` | successful data transmission and reception between ECUs | [TC-018](Test-Cases.md#tc-018) | Not Verified | — |
| `DRV-07` | `COND-DRV-07g` | integrity of transmitted and received data. | [TC-018](Test-Cases.md#tc-018) | Not Verified | — |
| `DRV-08` | `COND-DRV-08a` | Consistency of Timer1 drivers between ECUs | [TC-005](Test-Cases.md#tc-005) | Not Verified | — |
| `DRV-08` | `COND-DRV-08b` | correct configuration structure, fields and data types | [TC-009](Test-Cases.md#tc-009) | Not Verified | — |
| `DRV-08` | `COND-DRV-08c` | correct application of initial value and prescaler | [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-08` | `COND-DRV-08d` | application of compare value in compare mode | [TC-009](Test-Cases.md#tc-009), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-08` | `COND-DRV-08e` | HMI display timing control | [TC-009](Test-Cases.md#tc-009), [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `DRV-08` | `COND-DRV-08f` | Control ECU motor timing. | [TC-009](Test-Cases.md#tc-009), [TC-032](Test-Cases.md#tc-032) | Not Verified | — |
| `DRV-09` | `COND-DRV-09a` | Interrupt-based operation | [TC-009](Test-Cases.md#tc-009), [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-09` | `COND-DRV-09b` | normal-mode ISR | [TC-009](Test-Cases.md#tc-009), [TC-019](Test-Cases.md#tc-019) | Not Verified | — |
| `DRV-09` | `COND-DRV-09c` | compare-mode ISR | [TC-009](Test-Cases.md#tc-009), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-09` | `COND-DRV-09d` | successful callback registration | [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-09` | `COND-DRV-09e` | callback invocation following the appropriate interrupt. | [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-10` | `COND-DRV-10a` | Support for normal mode | [TC-009](Test-Cases.md#tc-009), [TC-019](Test-Cases.md#tc-019) | Not Verified | — |
| `DRV-10` | `COND-DRV-10b` | support for compare mode | [TC-009](Test-Cases.md#tc-009), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-10` | `COND-DRV-10c` | correct mode selection through the configuration structure | [TC-009](Test-Cases.md#tc-009), [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-10` | `COND-DRV-10d` | correct operation in each supported mode. | [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-11` | `COND-DRV-11a` | Correct `Timer1_init()` interface | [TC-009](Test-Cases.md#tc-009) | Not Verified | — |
| `DRV-11` | `COND-DRV-11b` | correct `Timer1_deInit()` interface | [TC-009](Test-Cases.md#tc-009) | Not Verified | — |
| `DRV-11` | `COND-DRV-11c` | correct `Timer1_setCallBack()` interface | [TC-009](Test-Cases.md#tc-009) | Not Verified | — |
| `DRV-11` | `COND-DRV-11d` | correct return and parameter types | [TC-009](Test-Cases.md#tc-009) | Not Verified | — |
| `DRV-11` | `COND-DRV-11e` | successful timer initialization | [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-11` | `COND-DRV-11f` | successful timer deinitialization | [TC-021](Test-Cases.md#tc-021) | Not Verified | — |
| `DRV-11` | `COND-DRV-11g` | successful callback registration. | [TC-019](Test-Cases.md#tc-019), [TC-020](Test-Cases.md#tc-020) | Not Verified | — |
| `DRV-12` | `COND-DRV-12a` | Connection to the Control ECU | [TC-004](Test-Cases.md#tc-004) | Not Verified | — |
| `DRV-12` | `COND-DRV-12b` | static pin configuration | [TC-004](Test-Cases.md#tc-004) | Not Verified | — |
| `DRV-12` | `COND-DRV-12c` | GPIO-based control | [TC-010](Test-Cases.md#tc-010) | Not Verified | — |
| `DRV-12` | `COND-DRV-12d` | correct driver interfaces and return types | [TC-010](Test-Cases.md#tc-010) | Not Verified | — |
| `DRV-12` | `COND-DRV-12e` | initialization of the buzzer pin as an output with the buzzer inactive | [TC-022](Test-Cases.md#tc-022) | Not Verified | — |
| `DRV-12` | `COND-DRV-12f` | successful buzzer activation | [TC-022](Test-Cases.md#tc-022) | Not Verified | — |
| `DRV-12` | `COND-DRV-12g` | successful buzzer deactivation. | [TC-022](Test-Cases.md#tc-022) | Not Verified | — |

## 6. Reverse Traceability — Test Case Index

This table records every test case specification and all approved conditions explicitly referenced by that case. It provides the reverse mapping required to identify the affected requirements when investigating test results, defects or changes.

| Test case | Title | Requirement groups | Test condition IDs | Approach | Priority | Status |
|---|---|---|---|---|---|---|
| [TC-001](Test-Cases.md#tc-001) | Verify dual-MCU simulation and build configuration | `SYS-01` | `COND-SYS-01a`, `COND-SYS-01b`, `COND-SYS-01c` | S | P1 | Not Run |
| [TC-002](Test-Cases.md#tc-002) | Review layered architecture and ECU responsibilities | `SYS-02`, `SYS-03`, `SYS-04` | `COND-SYS-02a`, `COND-SYS-02b`, `COND-SYS-02c`, `COND-SYS-03d`, `COND-SYS-04a`, `COND-SYS-04b`, `COND-SYS-04c`, `COND-SYS-04d`, `COND-SYS-04e` | S | P1 | Not Run |
| [TC-003](Test-Cases.md#tc-003) | Review HMI peripheral configuration | `SYS-03`, `DRV-02`, `DRV-03` | `COND-SYS-03a`, `COND-SYS-03b`, `COND-DRV-02a`, `COND-DRV-02b`, `COND-DRV-02c`, `COND-DRV-02d`, `COND-DRV-03a`, `COND-DRV-03b`, `COND-DRV-03d` | S | P1 | Not Run |
| [TC-004](Test-Cases.md#tc-004) | Review Control ECU peripheral connections | `DRV-04`, `DRV-05`, `DRV-12` | `COND-DRV-04b`, `COND-DRV-04c`, `COND-DRV-05b`, `COND-DRV-12a`, `COND-DRV-12b` | S | P1 | Not Run |
| [TC-005](Test-Cases.md#tc-005) | Compare shared drivers across both ECUs | `DRV-01`, `DRV-07`, `DRV-08` | `COND-DRV-01a`, `COND-DRV-07a`, `COND-DRV-08a` | S | P2 | Not Run |
| [TC-006](Test-Cases.md#tc-006) | Verify reuse of course and fan controller drivers | `DRV-01`, `DRV-02`, `DRV-04`, `DRV-05`, `DRV-06`, `DRV-07` | `COND-DRV-01b`, `COND-DRV-02f`, `COND-DRV-04a`, `COND-DRV-05a`, `COND-DRV-06a`, `COND-DRV-07b` | S | P2 | Not Run |
| [TC-007](Test-Cases.md#tc-007) | Review I2C initialization interface | `DRV-06` | `COND-DRV-06b`, `COND-DRV-06c`, `COND-DRV-06d` | S | P2 | Not Run |
| [TC-008](Test-Cases.md#tc-008) | Review shared UART initialization interface | `DRV-07` | `COND-DRV-07c`, `COND-DRV-07d` | S | P1 | Not Run |
| [TC-009](Test-Cases.md#tc-009) | Review Timer1 interfaces, modes and interrupt implementation | `DRV-08`, `DRV-09`, `DRV-10`, `DRV-11`, `SYS-03` | `COND-DRV-08b`, `COND-DRV-08d`, `COND-DRV-08e`, `COND-DRV-08f`, `COND-DRV-09a`, `COND-DRV-09b`, `COND-DRV-09c`, `COND-DRV-10a`, `COND-DRV-10b`, `COND-DRV-10c`, `COND-DRV-11a`, `COND-DRV-11b`, `COND-DRV-11c`, `COND-DRV-11d`, `COND-SYS-03c` | S | P1 | Not Run |
| [TC-010](Test-Cases.md#tc-010) | Review buzzer driver interface and implementation | `DRV-12` | `COND-DRV-12c`, `COND-DRV-12d` | S | P2 | Not Run |
| [TC-011](Test-Cases.md#tc-011) | Verify GPIO input and output behavior | `DRV-01` | `COND-DRV-01c`, `COND-DRV-01d` | C | P2 | Not Run |
| [TC-012](Test-Cases.md#tc-012) | Verify LCD driver in the selected data mode | `SYS-03`, `DRV-02` | `COND-SYS-03b`, `COND-DRV-02c`, `COND-DRV-02e` | C, I | P2 | Not Run |
| [TC-013](Test-Cases.md#tc-013) | Verify keypad detection and key mapping | `SYS-03`, `DRV-03` | `COND-SYS-03a`, `COND-DRV-03c` | C, I | P2 | Not Run |
| [TC-014](Test-Cases.md#tc-014) | Verify motor rotation direction and stop | `DRV-04` | `COND-DRV-04d`, `COND-DRV-04e`, `COND-DRV-04f` | C, I | P1 | Not Run |
| [TC-015](Test-Cases.md#tc-015) | Verify Timer0 PWM control across representative commands | `DRV-04` | `COND-DRV-04g` | C, I | P1 | Not Run |
| [TC-016](Test-Cases.md#tc-016) | Verify external EEPROM read/write and integrity over I2C | `DRV-05`, `DRV-06` | `COND-DRV-05c`, `COND-DRV-05d`, `COND-DRV-05e`, `COND-DRV-05f`, `COND-DRV-06f` | C, I | P1 | Not Run |
| [TC-017](Test-Cases.md#tc-017) | Verify I2C configuration parameter application | `DRV-06` | `COND-DRV-06e` | C | P2 | Not Run |
| [TC-018](Test-Cases.md#tc-018) | Verify UART configuration and bidirectional data integrity | `DRV-07` | `COND-DRV-07e`, `COND-DRV-07f`, `COND-DRV-07g` | C, I | P1 | Not Run |
| [TC-019](Test-Cases.md#tc-019) | Verify Timer1 normal mode and overflow callback | `DRV-08`, `DRV-09`, `DRV-10`, `DRV-11` | `COND-DRV-08c`, `COND-DRV-09a`, `COND-DRV-09b`, `COND-DRV-09d`, `COND-DRV-09e`, `COND-DRV-10a`, `COND-DRV-10c`, `COND-DRV-10d`, `COND-DRV-11e`, `COND-DRV-11g` | C | P1 | Not Run |
| [TC-020](Test-Cases.md#tc-020) | Verify Timer1 compare mode and compare callback | `DRV-08`, `DRV-09`, `DRV-10`, `DRV-11` | `COND-DRV-08c`, `COND-DRV-08d`, `COND-DRV-09a`, `COND-DRV-09c`, `COND-DRV-09d`, `COND-DRV-09e`, `COND-DRV-10b`, `COND-DRV-10c`, `COND-DRV-10d`, `COND-DRV-11e`, `COND-DRV-11g` | C | P1 | Not Run |
| [TC-021](Test-Cases.md#tc-021) | Verify Timer1 deinitialization | `DRV-11` | `COND-DRV-11f` | C | P2 | Not Run |
| [TC-022](Test-Cases.md#tc-022) | Verify buzzer initialization, activation and deactivation | `DRV-12` | `COND-DRV-12e`, `COND-DRV-12f`, `COND-DRV-12g` | C, I | P2 | Not Run |
| [TC-023](Test-Cases.md#tc-023) | Create and confirm a valid five-digit password | `FR-01`, `FR-02`, `FR-03`, `FR-04`, `FR-06`, `FR-19`, `SYS-03` | `COND-FR-01a`, `COND-FR-01b`, `COND-FR-01c`, `COND-FR-02a`, `COND-FR-02b`, `COND-FR-02c`, `COND-FR-03a`, `COND-FR-03b`, `COND-FR-04a`, `COND-FR-04d`, `COND-FR-06a`, `COND-FR-06b`, `COND-FR-19a`, `COND-SYS-03a`, `COND-SYS-03b` | E2E | P1 | Not Run |
| [TC-024](Test-Cases.md#tc-024) | Verify UART password submission and confirmed EEPROM storage | `FR-03`, `FR-04`, `SYS-04` | `COND-FR-03a`, `COND-FR-03b`, `COND-FR-03c`, `COND-FR-03d`, `COND-FR-04a`, `COND-FR-04b`, `COND-FR-04c`, `COND-SYS-04b` | I, E2E | P1 | Not Run |
| [TC-025](Test-Cases.md#tc-025) | Reject incomplete password credentials | `FR-01`, `FR-03`, `FR-04` | `COND-FR-01d`, `COND-FR-03b`, `COND-FR-04c` | E2E | P1 | Not Run |
| [TC-026](Test-Cases.md#tc-026) | Handle additional digits beyond the five-digit boundary | `FR-01` | `COND-FR-01e` | E2E | P1 | Not Run |
| [TC-027](Test-Cases.md#tc-027) | Handle non-numeric keys in password entry | `FR-01` | `COND-FR-01f` | E2E | P1 | Not Run |
| [TC-028](Test-Cases.md#tc-028) | Accept valid numeric password partitions and leading zeros | `FR-01` | `COND-FR-01c`, `COND-FR-01g` | E2E | P1 | Not Run |
| [TC-029](Test-Cases.md#tc-029) | Repeat creation after mismatching confirmations | `FR-04`, `FR-05` | `COND-FR-04c`, `COND-FR-05a`, `COND-FR-05b`, `COND-FR-05c`, `COND-FR-05d` | I, E2E | P1 | Not Run |
| [TC-030](Test-Cases.md#tc-030) | Verify main menu options and unrelated key handling | `FR-06` | `COND-FR-06a`, `COND-FR-06b`, `COND-FR-06c`, `COND-FR-06d` | E2E | P2 | Not Run |
| [TC-031](Test-Cases.md#tc-031) | Authorize door operation using the stored password | `FR-07`, `SYS-04` | `COND-FR-07a`, `COND-FR-07b`, `COND-FR-07c`, `COND-FR-07d`, `COND-SYS-04a`, `COND-SYS-04c` | I, E2E | P1 | Not Run |
| [TC-032](Test-Cases.md#tc-032) | Verify door cycle direction, phase durations and LCD synchronization | `FR-08`, `FR-09`, `FR-10`, `FR-11`, `SYS-03`, `SYS-04`, `DRV-08` | `COND-FR-08a`, `COND-FR-08b`, `COND-FR-09a`, `COND-FR-09b`, `COND-FR-10a`, `COND-FR-10b`, `COND-FR-10c`, `COND-FR-11a`, `COND-FR-11b`, `COND-FR-11c`, `COND-FR-11d`, `COND-SYS-03c`, `COND-SYS-04c`, `COND-DRV-08e`, `COND-DRV-08f` | E2E | P1 | Not Run |
| [TC-033](Test-Cases.md#tc-033) | Verify 100% commanded PWM during both rotation phases | `DRV-04` | `COND-DRV-04h` | I, E2E | P1 | Not Run |
| [TC-034](Test-Cases.md#tc-034) | Change password after valid existing-password authentication | `FR-12`, `FR-13` | `COND-FR-12a`, `COND-FR-12b`, `COND-FR-13a`, `COND-FR-13b`, `COND-FR-13c` | I, E2E | P1 | Not Run |
| [TC-035](Test-Cases.md#tc-035) | Preserve the previous password through mismatching new entries | `FR-13`, `FR-04`, `FR-05` | `COND-FR-13d`, `COND-FR-13e`, `COND-FR-04c`, `COND-FR-05a`, `COND-FR-05b` | I, E2E | P1 | Not Run |
| [TC-036](Test-Cases.md#tc-036) | Apply five-digit numeric entry constraints during password modification | `FR-13`, `FR-01` | `COND-FR-13a`, `COND-FR-13b`, `COND-FR-13e`, `COND-FR-01d`, `COND-FR-01e`, `COND-FR-01f` | I, E2E | P1 | Not Run |
| [TC-037](Test-Cases.md#tc-037) | Verify old-password invalidation and new-password authorization | `FR-13` | `COND-FR-13f`, `COND-FR-13g` | E2E | P1 | Not Run |
| [TC-038](Test-Cases.md#tc-038) | Verify successful authentication within the permitted attempts | `FR-07`, `FR-12`, `FR-14`, `FR-15` | `COND-FR-07e`, `COND-FR-12c`, `COND-FR-14a`, `COND-FR-14b`, `COND-FR-14d`, `COND-FR-14f`, `COND-FR-15a` | E2E | P1 | Not Run |
| [TC-039](Test-Cases.md#tc-039) | Verify third incorrect attempt triggers the 60-second security lockout | `FR-14`, `FR-15`, `FR-16`, `SYS-04` | `COND-FR-14a`, `COND-FR-14b`, `COND-FR-14c`, `COND-FR-14f`, `COND-FR-15a`, `COND-FR-15b`, `COND-FR-15c`, `COND-FR-16a`, `COND-FR-16b`, `COND-FR-16c`, `COND-SYS-04d` | I, E2E | P1 | Not Run |
| [TC-040](Test-Cases.md#tc-040) | Reject keypad input throughout security lockout | `FR-17` | `COND-FR-17a`, `COND-FR-17b`, `COND-FR-17c` | E2E | P1 | Not Run |
| [TC-041](Test-Cases.md#tc-041) | Recover to main menu and accept valid authentication after lockout | `FR-18` | `COND-FR-18a`, `COND-FR-18b`, `COND-FR-18c`, `COND-FR-18d` | E2E | P1 | Not Run |
| [TC-042](Test-Cases.md#tc-042) | Reset consecutive incorrect-attempt count after successful authentication | `FR-14` | `COND-FR-14e` | E2E | P1 | Not Run |
| [TC-043](Test-Cases.md#tc-043) | Reuse stored password after MCU restart | `FR-19` | `COND-FR-19b`, `COND-FR-19d`, `COND-FR-19e` | I, E2E | P1 | Not Run |
| [TC-044](Test-Cases.md#tc-044) | Reuse stored password after simulated power cycle | `FR-19` | `COND-FR-19c`, `COND-FR-19d`, `COND-FR-19e` | I, E2E | P1 | Not Run |
| [TC-045](Test-Cases.md#tc-045) | Reuse a successfully modified password after restart | `FR-19`, `FR-13` | `COND-FR-19d`, `COND-FR-19f`, `COND-FR-13f`, `COND-FR-13g` | I, E2E | P1 | Not Run |

## 7. Coverage Summary

### 7.1 Test design traceability

| Category | Requirement groups mapped / total | Conditions mapped / total | Distinct associated cases | Condition-to-case links |
|---|---:|---:|---:|---:|
| System requirements | 4/4 | 15/15 | 11 | 25 |
| Functional requirements | 19/19 | 77/77 | 22 | 104 |
| Software driver requirements | 12/12 | 70/70 | 22 | 88 |
| **Total** | **35/35** | **162/162** | **45** | **217** |

A case may cover conditions across multiple requirement categories; distinct case counts per category therefore overlap and are not additive. The 217 links are distinct condition-to-case pairs, not additional test cases or executions.

| Coverage metric | Calculation | Result |
|---|---|---:|
| Requirement mapping coverage | 35 ÷ 35 × 100 | 100% |
| Test condition mapping coverage | 162 ÷ 162 × 100 | 100% |
| Test case reverse traceability | 45 ÷ 45 × 100 | 100% |

All 35 requirement groups, 162 condition IDs and 45 test case IDs are represented. No orphan requirement groups, unmapped conditions, untraced test cases or unknown references were identified in the design mapping.

### 7.2 Initial verification and execution status

| Metric | Current result |
|---|---:|
| Fully verified requirement groups | 0/35 |
| Requirement verification coverage | 0% |
| Verified original instructor requirement groups | 0/34 |
| Verified supplementary requirement FR-19 | 0/1 |
| Verified test conditions | 0/162 |
| Executed test case specifications (Pass or Fail) | 0/45 |
| Execution rate | 0% |
| Passed | 0 |
| Failed | 0 |
| Blocked | 0 |
| Not Run | 45 |
| Test pass rate | N/A |
 
The 100% mapping results represent **test design coverage**, not verification coverage, a successful execution result or product conformance. The zero verified counts record the absence of completed verification evidence in this baseline; they do not indicate that all requirements fail.

Parameterized cases may involve multiple independent variants. Execution progress and individual observations will be recorded separately in the execution records and evidence files.

## 8. Verification Considerations and Maintenance

- Maintain separate traceability for the original instructor requirements and supplementary requirement FR-19.
- Record the relevant firmware revision, variant, execution record and evidence reference before updating condition verification status.
- Link a defect or static finding ID to each affected condition and test case once it is formally documented. Preserve the distinction between static review findings and dynamically reproduced defects.
- Record the original 50% PWM configuration as the documented DRV-04 deviation. COND-DRV-04h is linked to TC-033 and requires a separately approved, identified 100% PWM verification configuration. The original demonstration configuration does not establish a passing verification result.
- Course-driver reference availability, component harness readiness and Proteus observation limitations will be assessed during preparation or execution. If a required verification activity cannot reach a valid verdict, record the limitation and apply the defined status rather than assuming compliance.
- Retain traceability when requirements or test specifications change: review impacted conditions and cases, update the affected links, check both directions again, and preserve revision history.
- Use the related requirement, condition and test case IDs when selecting confirmation and regression tests after authorized firmware corrections.

## 9. Revision History

| Version | Date | Author | Description |
|---|---|---|---|
| 1.0 | 25 December 2026 | Bahaa Magdy | Initial approved matrix establishing bidirectional traceability for all 35 requirement groups, 162 test conditions and 45 test cases. |
