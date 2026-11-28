# Testing and results

## What the project team reported (from the project report)

These are the authors' statements. They have not been re-run or independently verified.

- Test materials: metal (aluminium foil, nails), wet (fruit peels, tea bags), dry (paper, plastic wrappers).
- The report states the system "was tested repeatedly and showed >90% classification accuracy".
  No trial counts or per-class table are given in the report.
- Metal detection was described as consistently accurate; wet/dry detection depended on the rain
  sensor's sensitivity; some mixed or ambiguous waste was misclassified.

Reported test cases (report Appendix F):

| # | Case | Reported result |
|---|------|-----------------|
| 1 | Plastic bottle (dry waste) | Pass |
| 2 | Banana peel (wet waste) | Pass |
| 3 | Metal can (metallic waste) | Pass |
| 4 | Mixed waste | Not segregated properly; needs manual intervention |

## What was checked while preparing this repository

| Check | Result |
|-------|--------|
| Sketch code compared with the original file | Identical (only a header comment was added) |
| Syntax-only C++ compile (`g++ -fsyntax-only -Wall`) against stub `Arduino.h`, `Servo.h`, `CheapStepper.h` written for this check | Passed with no errors or warnings |
| Compile with the real Arduino core and real `CheapStepper` library | **Not done** (no `arduino-cli` and no network access in the preparation environment) |
| Run on hardware | **Not done** |

## Problems the team reported

- Difficulty distinguishing wet waste that has low moisture.
- Servo jamming with large or irregular objects.
- Ambient humidity affecting rain-sensor readings.
- Regular sensor calibration needed.
