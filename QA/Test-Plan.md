# Software Test Plan
## Door Locker Security System

## 1. Document Information

| Item | Description |
|---|---|
| Project | Door Locker Security System |
| Document | Software Test Plan |
| Document ID | TP-DLSS-001 |
| Author | Bahaa Magdy |
| Version | 1.3 |
| Date | 26 December 2026 |
| Status | Approved |
| Requirements Baseline | Requirements.md v1.2 (editorial revision of approved v1.1; requirements unchanged) |
| Testing Approach | Risk-Based, Requirements-Based Testing |
| Testing Framework | ISTQB CTFL v4 Principles |

## 2. Introduction

I prepared this test plan to define the approach, scope, resources, activities and completion criteria for testing my Door Locker Security System.

I developed this educational embedded software project using two ATmega32 microcontrollers, UART communication and a layered software architecture. My objective is to apply structured software testing practices to the existing project.

Testing will be based on the original course specification and the approved requirements, using static verification and Proteus simulation.

## 3. Test Objectives

My testing objectives are to:

- Verify compliance with the approved Software Requirements Specification.
- Validate the functional behavior of the complete system.
- Identify defects in software components and integrated functionality.
- Verify communication between the HMI ECU and Control ECU.
- Verify password creation, confirmation, authentication, modification and reuse of a valid stored password after restart.
- Validate door motor direction, timing and PWM control.
- Verify alarm activation and security lockout behavior.
- Evaluate the required software driver interfaces and functionality.
- Establish traceability between requirements, test cases, results and defects.
- Verify software corrections through confirmation and regression testing.
- Provide documented evidence of the system's tested behavior and remaining limitations.

## 4. Test Scope

| Area | Testing Scope |
|---|---|
| System architecture | Layered architecture and ECU responsibilities |
| Password creation | Five-digit input, masking, confirmation and EEPROM storage |
| Authentication | Valid and invalid passwords, attempt limits and authorization |
| Password modification | Existing password validation and new password confirmation |
| Password persistence (FR-19) | Reuse of a previously confirmed valid EEPROM password after system restart or power cycle |
| Main menu | Display and selection of available operations |
| Motor control | Rotation direction, duration, holding phase and PWM duty cycle |
| Alarm | Buzzer activation and duration |
| Security lockout | Input rejection and return to the main menu |
| UART communication | Data exchange between both ECUs |
| I2C communication | Communication with external EEPROM |
| Timer1 | Configuration, operating modes, interrupts and callbacks |
| Peripheral drivers | GPIO, LCD, keypad, EEPROM, DC motor and buzzer |
| Documentation | Accuracy, completeness and consistency with the specification |

## 5. Test Basis

I will use the following documents and technical artifacts during test analysis and design:

| Reference | Description |
|---|---|
| `Final_Project.pdf` | Original instructor-provided project specification |
| [Requirements.md](Requirements.md) | Software Requirements Specification, Version 1.2 (editorial revision; v1.1 requirements unchanged) |
| [README.md](../README.md) | System architecture and implementation documentation |
| [Legacy Test Cases](../Docs/Archive/Legacy-Test-Cases.md) | Superseded preliminary functional test cases retained for historical reference |
| HMI ECU source code | Application and peripheral driver implementation |
| Control ECU source code | Application and peripheral driver implementation |
| Proteus project | System simulation and peripheral connections |
| ATmega32 datasheet | Technical verification of microcontroller behavior |

I will derive expected results from the approved requirements rather than the behavior of the current implementation. If the two differ, the requirements take precedence.

I will document and resolve unclear requirements before assigning definitive acceptance verdicts.

## 6. Test Items

### 6.1 HMI ECU

- HMI application logic.
- Keypad driver.
- LCD driver.
- GPIO driver.
- UART driver.
- Timer1 driver.

### 6.2 Control ECU

- Control application logic.
- Password comparison, storage and reuse following restart.
- DC motor driver.
- Timer0 PWM driver.
- Buzzer driver.
- External EEPROM driver.
- GPIO driver.
- UART driver.
- I2C driver.
- Timer1 driver.

### 6.3 Integrated System

- UART communication between ECUs.
- I2C communication between the Control ECU and EEPROM.
- Complete system state transitions.
- Password validation and authorization.
- Synchronized motor and LCD operations.
- Alarm and security lockout workflows.

## 7. Test Strategy

### 7.1 Static Testing

I will perform static testing without executing the firmware. The activities include:

- Requirements review.
- Source-code inspection.
- Architecture review.
- Driver interface verification.
- Test case review.
- Documentation consistency review.
- Identification of incorrect register configurations and control-flow behavior.

I will distinguish static review findings from defects reproduced during dynamic testing. The initial source-code audit is complete; I will review its findings against the approved requirements and track them for further verification.

### 7.2 Dynamic Testing

I will perform dynamic testing by executing the firmware in the Proteus simulation environment. The activities include:

- Functional testing.
- Component testing.
- Component integration testing.
- System testing.
- Timing verification.
- Confirmation testing.
- Regression testing.

I will use primarily manual test execution for the initial dynamic testing cycle. I may introduce automated tests in a separate, later phase following approval.

### 7.3 Test Levels

| Test Level | Objective | Example |
|---|---|---|
| Component Testing | Verify individual software functions and drivers | Timer1 configuration |
| Component Integration Testing | Verify interactions between components | UART and EEPROM communication |
| System Testing | Verify complete end-to-end behavior | Password authentication followed by door operation |
| Requirements-Based Acceptance Assessment | Evaluate compliance with the educational specification | Verification of mandatory functional requirements |

Component-level verification may require isolated test firmware or controlled test harnesses. I will keep these test artifacts separate from the original firmware baseline.

### 7.4 Test Types

| Test Type | Application |
|---|---|
| Functional Testing | Password handling, menu operations and alarm behavior |
| Non-functional Testing | Specified timing and relevant simulation-based reliability |
| Black-box Testing | Input and output behavior based on requirements |
| White-box Testing | Source-code paths, decisions and driver logic |
| Confirmation Testing | Verification that a specific reported defect has been corrected |
| Regression Testing | Verification that software changes have not adversely affected existing functionality |

### 7.5 Test Design Techniques

I will select appropriate test design techniques, including:

- Equivalence partitioning.
- Boundary value analysis.
- Decision table testing.
- State transition testing.
- Statement testing.
- Branch testing.
- Error guessing.
- Exploratory testing.

Technique selection will depend on the requirement, associated risk and available testing environment.

### 7.6 Test Case Prioritization

I will prioritize test cases using the following classifications:

| Priority | Description |
|---|---|
| P1 — High | Mandatory functionality, authentication, timing, password integrity and issues that prevent further testing |
| P2 — Medium | Supporting functionality, input handling and peripheral behavior |
| P3 — Low | Lower-risk or optional exploratory scenarios |

I will also account for dependencies when planning test execution. For example, successful password initialization is required before many authentication and door operation tests can be performed.

### 7.7 Confirmation and Regression Strategy

After a defect is corrected, I will:

1. Re-execute the test case that revealed the original defect.
2. Verify the corrected behavior against the approved requirement.
3. Execute related regression tests.
4. Record the new firmware version, actual result and evidence.
5. Update the defect status based on the verification result.

I will evaluate changes to shared drivers for possible effects on both ECUs.

## 8. Test Environment

### 8.1 Simulation Configuration

| Item | Configuration |
|---|---|
| Simulation Tool | Proteus |
| Microcontrollers | Two ATmega32 MCUs |
| MCU Frequency | 8 MHz |
| HMI Peripherals | 2×16 LCD and 4×4 keypad |
| Control Peripherals | M24C16 EEPROM, DC motor, L293D motor driver and buzzer |
| Inter-ECU Communication | UART |
| EEPROM Communication | I2C |
| Motor Speed Control | Timer0 PWM |
| Timing Control | Timer1 |
| Measurement Tools | Proteus virtual oscilloscope, simulation-time measurements and available virtual instruments |

### 8.2 Development and Documentation Tools

| Tool | Purpose |
|---|---|
| Eclipse IDE | Firmware development and project configuration |
| AVR-GCC / WinAVR | Firmware compilation |
| Proteus | Dynamic test execution |
| Git | Source-code version control |
| GitHub | Repository and QA documentation management |
| Markdown | Test documentation |
| GitHub Issues | Optional defect tracking after approval |

I will record the exact software versions, compiler options and simulation settings when preparing the test environment.

### 8.3 Firmware Baseline

I identified the following commit as the initial firmware baseline for this test plan:

`0c13cf141a5ca41d58840eb3ece71b31a1ca0d39`

Before dynamic testing, I will:

- Build both ECUs from the identified source revision.
- Record the compiler version and build configuration.
- Load the corresponding firmware files into Proteus.
- Confirm that both MCU frequencies are set to 8 MHz.
- Record the exact firmware artifacts used.

I will not assume that existing simulation binaries match the source code without verification.

### 8.4 Timing and PWM Measurements

I will measure the following operation durations using simulation time rather than computer wall-clock time:

| Operation | Nominal requirement | Approved tolerance | Acceptable simulation-time range |
|---|---:|---:|---:|
| Unlocking rotation | 15 s | ±0.5 s | 14.5–15.5 s |
| Holding phase | 3 s | ±0.5 s | 2.5–3.5 s |
| Locking rotation | 15 s | ±0.5 s | 14.5–15.5 s |
| Buzzer activation | 60 s | ±1 s | 59–61 s |
| LCD lockout error message | 60 s | ±1 s | 59–61 s |

The inclusive acceptance ranges are defined by clarification CLR-01 in Requirements.md. I will record the measured simulation time and measurement resolution.

I will assess PWM using the motor driver's enable signal and configured duty cycle. To verify DRV-04, I will use a separately identified firmware configuration that commands 100% duty cycle during rotation. I will record the original 50% baseline as a deviation from DRV-04, not as a passing result. I may retain a 50% demonstration configuration for visual clarity, provided its firmware version and configuration are recorded. Any firmware configuration change will follow the documented change-control process.

I will observe motor rotation direction using the available simulation model. Actual motor RPM and physical door position cannot be quantitatively verified using the current simulation configuration.

## 9. Test Data

I will use synthetic test data suitable for repeatable simulation-based testing.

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

I will establish the required EEPROM and system states during test preparation.

I will define the preconditions, input data and expected result for each test case to ensure repeatability.

## 10. Risk Management

I will use risk-based testing to prioritize verification activities.

### 10.1 Risk Assessment Method

I will calculate risk levels using:

**Risk Score = Likelihood × Impact**

I will rate both likelihood and impact on a scale from 1 to 3.

| Rating | Likelihood | Impact |
|---|---|---|
| 1 | Low | Minor effect on project functionality |
| 2 | Medium | Partial loss of functionality or testing efficiency |
| 3 | High | Failure of core functionality or a mandatory requirement |

| Score | Risk Level |
|---|---|
| 1–2 | Low |
| 3–4 | Medium |
| 6–9 | High |

These ratings are my qualitative estimates for the educational project. I will reassess them as testing progresses.

### 10.2 Product Risks

| Risk ID | Product Risk | L | I | Score | Mitigation |
|---|---|---:|---:|---:|---|
| PR-01 | Incorrect authentication or unauthorized door operation | 3 | 3 | 9 | Negative authentication and state transition testing |
| PR-02 | Existing password overwritten before confirmation | 3 | 3 | 9 | Password creation and modification tests |
| PR-03 | Incorrect motor or alarm timing | 3 | 3 | 9 | Timer1 inspection and simulation timing measurements |
| PR-04 | Incorrect communication between ECUs | 3 | 3 | 9 | UART component integration testing |
| PR-05 | Incorrect EEPROM data handling | 3 | 3 | 9 | Storage and password verification tests |
| PR-06 | Invalid lockout behavior | 2 | 3 | 6 | Authentication boundary and lockout tests |
| PR-07 | Firmware becomes unresponsive | 3 | 3 | 9 | Component inspection and controlled execution |
| PR-08 | Incorrect PWM duty cycle | 3 | 2 | 6 | Oscilloscope measurements |
| PR-09 | Incorrect keypad input detection | 2 | 2 | 4 | Input handling and boundary testing |
| PR-10 | Incorrect LCD status messages | 2 | 2 | 4 | Display and state transition verification |
| PR-11 | Existing EEPROM password not reused after restart | 3 | 2 | 6 | Restart and subsequent authentication tests against FR-19 |

### 10.3 Project Risks

| Risk ID | Project Risk | L | I | Score | Mitigation |
|---|---|---:|---:|---:|---|
| JR-01 | Differences between simulation binaries and source code | 3 | 3 | 9 | Rebuild and record firmware versions |
| JR-02 | Ambiguous requirements or acceptance criteria | 3 | 3 | 9 | Maintain and resolve the requirements clarification register |
| JR-03 | Proteus simulation limitations | 2 | 3 | 6 | Document simulation limitations and identify tests that cannot reach a valid verdict |
| JR-04 | Limited test independence (I am also the original developer) | 3 | 2 | 6 | Structured reviews, requirements-based tests and documented evidence |
| JR-05 | Insufficient time for complete test execution | 2 | 2 | 4 | Risk-based prioritization and progress monitoring |
| JR-06 | Incomplete test evidence | 2 | 2 | 4 | Standardized execution records and evidence naming |

### 10.4 Resolved Requirements Clarifications

| ID | Agreed decision | Effect on testing |
|---|---|---|
| CLR-01 | Approved timing tolerance ranges | Use Section 8.4 for timing verdicts. |
| CLR-02 | Reuse the stored valid password after restart | Verify supplementary requirement FR-19 using persisted-password and initial-setup scenarios. |
| CLR-03 | UART fault recovery is optional | Test normal UART communication; fault recovery is not a mandatory acceptance criterion. |
| CLR-04 | EEPROM fault recovery is optional | Test normal EEPROM operations; fault recovery is not a mandatory acceptance criterion. |
| CLR-05 | Verify at 100% PWM; 50% for demonstration | Assess DRV-04 using the 100% verification configuration; retain the 50% baseline result as a deviation. |
| CLR-06 | Meaningful, readable LCD abbreviations permitted | Verify intended message meaning, display readability and the appropriate system state and timing. |

I have resolved all six initial clarifications. I will document any newly identified ambiguity and resolve it before assigning a definitive verdict where necessary.

## 11. Entry and Exit Criteria

### 11.1 Static Testing Entry Criteria

- Original specification or approved requirements available.
- Relevant source code and documentation accessible.
- Review scope identified.

### 11.2 Static Testing Exit Criteria

- Requirements and relevant source files reviewed.
- Identified inconsistencies documented.
- Static findings assigned identifiers and provisional severity.
- Unresolved requirements recorded.
- Findings prioritized for dynamic verification where applicable.

### 11.3 Dynamic Testing Entry Criteria

- Approved test plan available.
- Relevant test cases and expected results reviewed.
- Required test data prepared.
- Proteus environment configured.
- Both ECU firmware builds identified and loaded.
- Test prerequisites and dependencies established.
- Basic smoke testing completed for dependent functional scenarios.

If a smoke test fails, I will record the blocking defect and mark dependent scenarios as Blocked rather than Fail without execution.

### 11.4 Initial Test Cycle Exit Criteria

- All planned mandatory test cases have been executed, or justified exceptions documented.
- Actual results and test statuses have been recorded.
- Reproduced defects have been documented.
- Supporting evidence has been collected where practical.
- Requirement coverage and remaining risks have been assessed.
- A test progress or completion report has been prepared.

I may complete the initial test cycle with unresolved defects, provided the completion criteria are satisfied. Completion of testing does not imply that all requirements have passed verification.

### 11.5 Final Educational Conformance Criteria

I will report the system as conforming to the agreed educational baseline only when:

- All 35 agreed requirement groups (34 original instructor groups plus FR-19) are mapped to appropriate verification activities.
- All mandatory conditions within those groups have been satisfactorily verified.
- No unresolved critical or high-severity defects remain against the mandatory requirements.
- Required confirmation and regression tests have been completed successfully.
- Any exceptions or approved deviations are explicitly documented.
- Unresolved clarifications affecting conformance have been addressed.

If these conditions cannot be met, I will document the remaining nonconformities, limitations and residual risks in the completion report.

## 12. Suspension and Resumption Criteria

Testing may be suspended when:

- Firmware compilation fails.
- Proteus cannot load or execute the intended firmware.
- A blocking defect prevents further meaningful execution.
- The system becomes unresponsive and cannot be restored to the required initial state.
- Required test data, environment configuration or acceptance criteria are unavailable.

Testing may resume when:

- The blocking condition has been resolved.
- A usable environment and firmware baseline have been established.
- Relevant test prerequisites are satisfied.
- The affected test cases have been reviewed.

Independent test cases may continue where the blocking condition does not affect their validity.

## 13. Defect Management

### 13.1 Defect Reporting

I will include the following information in each defect report, where applicable:

- Unique defect ID.
- Defect title and description.
- Related requirement and test case IDs.
- Firmware version or commit SHA.
- Test environment.
- Preconditions.
- Steps to reproduce.
- Expected result.
- Actual result or explicitly identified static-review prediction.
- Supporting evidence.
- Severity.
- Priority.
- Current status.

I will not classify static findings as dynamically reproduced defects without execution evidence.

### 13.2 Defect Severity

| Severity | Description |
|---|---|
| Critical | Failure of a fundamental intended function or a defect that prevents meaningful system operation |
| High | Significant violation of a mandatory requirement |
| Medium | Partial functional failure or incorrect supporting behavior |
| Low | Minor issue with limited functional impact |

I will assess severity according to the defect's impact on the approved project requirements, intended functionality and testing objectives.

### 13.3 Defect Priority

| Priority | Description |
|---|---|
| P1 | Requires immediate investigation or correction |
| P2 | Requires correction during the planned test cycle |
| P3 | Can be addressed later or considered as an optional improvement |

Severity represents the impact of the defect, while priority represents the urgency of addressing it.

### 13.4 Defect Life Cycle

I will use the following defect workflow:

New → Reviewed → Assigned → In Progress → Fixed → Confirmation Testing → Closed

Alternative statuses may include:

- Reopened.
- Deferred.
- Rejected.
- Needs Clarification.
- Not Reproduced.

I will document the reason for deferring or rejecting a defect.

## 14. Roles and Responsibilities

| Role | Responsibility |
|---|---|
| Project Owner | Approve scope, requirements and proposed changes |
| Test Analyst | Review requirements and design test cases |
| Test Engineer | Execute tests and collect evidence |
| Developer | Investigate and correct firmware defects |
| Reviewer | Review requirements, test documentation and defect evidence |

As the original developer and owner of this individual educational portfolio project, I am responsible for the project and its QA activities. I may perform the test analyst, test engineer, developer and reviewer roles listed above.

Because I also developed the system, the testing has limited independence. I will document that limitation and use structured reviews, requirements-based tests and recorded evidence to reduce potential bias. The instructor's specification remains the requirements authority; I do not assume additional instructor participation or approval.

## 15. Test Schedule and Resources

I have organized the testing work into the following milestones:

| Phase | Activity | Estimated Effort |
|---|---|---:|
| 1 | Test planning and risk assessment | 1–2 hours |
| 2 | Test analysis, design and traceability | 2–3 hours |
| 3 | Environment preparation and smoke testing | 1–2 hours |
| 4 | Initial test execution | 4–6 hours |
| 5 | Defect documentation and review | 1–2 hours |
| 6 | Confirmation and regression testing | 2–4 hours |
| 7 | Test completion report | 1 hour |
| **Total** | **Estimated testing effort** | **12–20 hours** |

These are my preliminary effort estimates and exclude the time required to implement firmware corrections.

My estimates assume access to the existing Proteus and AVR development environment. I have not assumed any additional hardware purchase or financial budget.

I will record the actual testing effort and adjust the schedule when necessary.

## 16. Test Monitoring and Control

### 16.1 Test Metrics

I will collect the following metrics:

| Metric | Calculation or Description |
|---|---|
| Total Planned Tests | Number of test cases included in the relevant test cycle |
| Executed Tests | Number of cases with a Pass or Fail verdict |
| Passed Tests | Number of executed cases meeting expected results |
| Failed Tests | Number of executed cases not meeting expected results |
| Blocked Tests | Number of cases that could not reach a valid verdict |
| Not Run Tests | Number of cases awaiting execution |
| Execution Rate | Executed tests ÷ planned tests × 100 |
| Pass Rate | Passed tests ÷ executed tests × 100 |
| Requirement Mapping Coverage | Requirement groups mapped to verification activities ÷ 35 × 100 |
| Requirement Verification Coverage | Fully verified requirement groups ÷ 35 × 100 |
| Defect Count | Number of recorded defects by severity and status |
| Testing Effort | Actual time spent on testing activities |

I will report the pass rate as not applicable when no tests have been executed.

I will consider a requirement group fully verified only when all its mandatory conditions satisfy the applicable verification criteria. I will report approved deviations separately and distinguish coverage of the 34 original instructor requirement groups from verification of supplementary requirement FR-19.

### 16.2 Test Status Definitions

| Status | Definition |
|---|---|
| Pass | Actual result matches the approved expected result |
| Fail | Actual result does not match the approved expected result |
| Blocked | An issue or unresolved prerequisite prevents a valid verdict |
| Not Run | Test has not been executed |

### 16.3 Test Progress Reporting

I will review test progress at the end of each testing session or completed test cycle. My reports will include:

- Test execution progress.
- Passed, failed, blocked and unexecuted tests.
- Newly identified defects.
- Remaining product and project risks.
- Deviations from the planned schedule.
- Required corrective actions.
- Planned next activities.

### 16.4 Test Control

When testing deviates from the plan, I may take the following corrective actions:

- Reprioritizing test cases.
- Revising the schedule.
- Resolving environment problems.
- Clarifying acceptance criteria.
- Expanding tests around affected functionality.
- Updating the regression test scope.

I will document all significant changes to the approved test plan.

## 17. Configuration and Evidence Management

I will use Git and GitHub to maintain traceable versions of the firmware and QA documentation. I will preserve the original firmware baseline until initial testing evidence has been recorded, and introduce firmware corrections through controlled commits or branches following approval.

Test execution evidence may include:

- Proteus screenshots.
- Simulation recordings.
- Virtual oscilloscope measurements.
- Compiler output.
- Driver test logs.
- Observations recorded during execution.

I will use consistent evidence naming, such as:

`TC-019_Run-01_Motor-Timing.png`

I will record the corresponding test case, test date, firmware version and evidence location for each execution.

## 18. Test Deliverables

| Deliverable | Description | Status |
|---|---|---|
| Requirements.md | Approved software requirements baseline | Published |
| Test-Plan.md | Testing strategy and management plan | Published |
| Test-Conditions.md | Approved test conditions | Published |
| Test-Cases.md | Detailed manual and driver verification test cases | Published |
| Traceability-Matrix.md | Requirements and test traceability | Published |
| Test-Environment.md | Environment configuration and verification record | Published |
| Defect-Reports.md | Static findings and reproduced defect reports | Planned |
| Test-Execution-Report.md | Documented test execution results | Planned |
| Evidence/ | Supporting setup and execution evidence | Setup evidence published; execution evidence pending |

I retained the 24 preliminary test cases in [Legacy-Test-Cases.md](../Docs/Archive/Legacy-Test-Cases.md) as a historical record. These test cases have been superseded by the approved 45-case test suite and are not used as the acceptance or execution baseline for formal testing.

## 19. Assumptions and Constraints

### Assumptions

- The original instructor specification remains the primary requirements authority.
- The approved requirements document accurately reflects the intended educational scope.
- The required Proteus project and development tools are available.
- Test data and evidence can be recorded without exposing real credentials.
- Optional enhancements require separate approval.

### Constraints

- Testing is limited to static verification and the available Proteus simulation environment.
- Certain driver-level test scenarios may require separately prepared test firmware.
- No independent testing team is assigned.
- Any newly identified requirement clarification shall be documented and remain visible in test reporting until resolved.

## 20. References

1. Eng. Mohamed Tarek, Final Project — Door Locker Security System, original embedded systems course specification.
2. [Software Requirements Specification, Version 1.2](Requirements.md) (editorial revision of the approved v1.1 requirements baseline).
3. [ISTQB Certified Tester Foundation Level Syllabus v4.0.1](https://istqb.org/wp-content/uploads/2024/11/ISTQB_CTFL_Syllabus_v4.0.1.pdf), particularly Chapters 1, 3, 4 and 5.
4. ATmega32 microcontroller datasheet.
5. Door Locker Security System GitHub repository and associated implementation documentation.

## 21. Approval

| Role | Name | Status |
|---|---|---|
| Project Owner | Bahaa Magdy | Approved — 26 December 2026 |

## 22. Revision History

| Version | Date | Author | Description |
|---|---|---|---|
| 0.1 | 25 December 2026 | Bahaa Magdy | Initial test plan based on the approved requirements specification and ISTQB CTFL v4 principles. |
| 0.2 | 25 December 2026 | Bahaa Magdy | Simplified scope and contextual statements to align with the educational purpose of the project while retaining relevant simulation limitations. |
| 1.0 | 25 December 2026 | Bahaa Magdy | Approved test plan published to the project repository. |
| 1.1 | 25 December 2026 | Bahaa Magdy | Approved revision aligning the test plan with clarified acceptance criteria and additional requirement FR-19. |
| 1.2 | 25 December 2026 | Bahaa Magdy | Approved editorial revision for clarity and ownership of testing activities; added Test-Conditions.md to the deliverables. Testing scope, strategy and acceptance criteria remain unchanged. |
| 1.3 | 26 December 2026 | Bahaa Magdy | Editorial revision to update archived test case references and published deliverable statuses. Testing scope, strategy and acceptance criteria remain unchanged. |
