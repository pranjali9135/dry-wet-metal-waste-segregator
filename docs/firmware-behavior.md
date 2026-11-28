# Firmware behavior

This describes what `firmware/WasteSegregator/WasteSegregator.ino` actually does, read directly
from the code. It was checked by reading and by a syntax-only compile against stub headers; it has
**not** been run on hardware by the repository preparer (see `docs/testing.md`).

## Setup

1. Serial at 9600 baud.
2. D6 `INPUT_PULLUP`, D5 `INPUT`, D12 `OUTPUT`, A0 `INPUT`.
3. Servo attached to D7; stepper speed set to 17 RPM.
4. Servo is driven to 180 degrees, waits 1 s, then to 70 degrees (rest position), waits 1 s.

## Main loop (repeats forever)

Each pass reads A0, D6 and D5 once, prints the three values to Serial, then evaluates two
**independent** `if` blocks in this order.

### 1. Metal (`proximityState == 0`)

Does not require the IR sensor.

| Step | Action |
|------|--------|
| 1 | Buzzer: one 1 kHz tone, 500 ms |
| 2 | Wait 1 s |
| 3 | Stepper 240 degrees clockwise |
| 4 | Wait 1 s, servo to 180, wait 1 s, servo to 70, wait 1 s |
| 5 | Stepper 240 degrees counter-clockwise, wait 1 s |

### 2. Dry / wet (`irValue == 0`, object present)

Uses the A0 reading taken at the top of the loop pass.

| Class | Condition | Action |
|-------|-----------|--------|
| Dry | `rainValue < 500` | 2 short beeps; servo 180 then 70 (no stepper movement) |
| Wet | `rainValue >= 500` | 3 short beeps; stepper 120 degrees CW; servo 180 then 70; stepper 120 degrees CCW |

The threshold (500) is a hard-coded value with the comment "Adjust threshold as needed".

## Observations from reading the code

These are not claimed to be hardware-verified; they follow from the code as written.

- **Metal and IR are not mutually exclusive.** If a metal object trips both D6 and D5 in the same
  pass, the metal sequence runs and then the dry/wet block also runs, using the readings taken
  before the metal sequence started. The same object can therefore be dispatched twice.
- **Blocking delays.** Each sorting action takes several seconds, during which no sensor is read.
- **No debounce / no averaging** on the digital or analog inputs.
- **Serial output on every pass** with no delay, so the monitor scrolls continuously.
- The appendix algorithm in the report ("rotate the stepper to the correct bin"; dry as the
  default else-case) is a simplified description. The code above is the source of truth.
