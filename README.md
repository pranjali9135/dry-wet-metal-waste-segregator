<<<<<<< HEAD
# Dry, Wet and Metal Waste Segregator

An Arduino UNO based prototype that detects an incoming piece of waste and sorts it as **dry**, **wet** or **metal** using an IR sensor, a rain/moisture sensor and an inductive proximity sensor, with a stepper motor and a servo to move the item toward the right bin.

Developed as a T.E. (Electronics & Telecommunication) mini project at Dhole Patil College of Engineering, Pune (Savitribai Phule Pune University, academic year 2024-25).

![Prototype](images/prototype.jpg)

## Problem statement

Waste is mostly separated by hand, which exposes workers to health risks, contaminates recyclables and burdens landfills. Existing automated segregators tend to be expensive and aimed at industrial or municipal use. This project builds a low-cost, Arduino-based segregator suitable for a household or small-scale setting.

## Objectives

- Classify waste as dry, wet or metal using low-cost sensors.
- Use a stepper motor and a servo to direct the item toward the corresponding bin.
- Give audio feedback (buzzer) for each classification.
- Keep the design compact, battery powered and inexpensive.

## Features (implemented in the firmware)

- Metal detection with an inductive proximity sensor (D6).
- Object presence detection with an IR obstacle sensor (D5).
- Wet / dry decision from the rain-sensor analog value with a fixed threshold of 500 (A0).
- Distinct buzzer patterns: one long beep (metal), two short beeps (dry), three short beeps (wet).
- Stepper rotation of 240 degrees for metal and 120 degrees for wet, then return to the idle position; servo flap actuation for every class.
- Sensor values printed to Serial at 9600 baud for calibration.
- Battery powered (2 x 18650 in series).

## Technologies and tools

- Arduino UNO (ATmega328P), C++ (Arduino framework)
- Arduino IDE or `arduino-cli`
- Libraries: `CheapStepper`, `Servo`

## Hardware and software requirements

**Hardware:** Arduino UNO, IR obstacle sensor module, rain sensor plate with module, inductive proximity sensor, 28BYJ-48 stepper with ULN2003 driver board, SG90/MG90S servo, buzzer, 2 x 18650 cells with holder, jumper wires. Details and the pin map are in [`docs/hardware.md`](docs/hardware.md).

**Software:** Arduino IDE 1.8.x / 2.x (or `arduino-cli`), the `CheapStepper` library (install from Library Manager). `Servo` ships with the Arduino IDE.

## Architecture and working principle

![Block diagram](images/block-diagram.png)

The three sensors feed the ATmega328P. The microcontroller drives the stepper through a ULN2003 driver and the servo and buzzer directly. A battery pack supplies power.

Working principle, as implemented in the code (full detail in [`docs/firmware-behavior.md`](docs/firmware-behavior.md)):

1. The loop reads the rain sensor (A0), proximity sensor (D6) and IR sensor (D5), and prints them over Serial.
2. If the proximity sensor reads LOW, the item is treated as **metal**: one beep, the stepper turns 240 degrees clockwise, the servo flap opens and closes, and the stepper returns.
3. If the IR sensor reads LOW (object present): a rain value below 500 is **dry** (two beeps, servo flap only); otherwise **wet** (three beeps, stepper 120 degrees clockwise, servo flap, stepper back).

## Folder structure

```
dry-wet-metal-waste-segregator/
├── README.md
├── LICENSE
├── .gitignore
├── firmware/
│   └── WasteSegregator/
│       └── WasteSegregator.ino      # Arduino sketch
├── docs/
│   ├── hardware.md                  # components, pin map, wiring notes
│   ├── firmware-behavior.md         # what the code does, observations
│   └── testing.md                   # reported results and checks performed
└── images/
    ├── block-diagram.png
    ├── circuit-diagram.png
    └── prototype.jpg
```

## Installation and setup

1. Wire the hardware following [`docs/hardware.md`](docs/hardware.md) and the diagram below.
2. Install the Arduino IDE.
3. In **Sketch > Include Library > Manage Libraries**, install **CheapStepper**.
4. Open `firmware/WasteSegregator/WasteSegregator.ino` (the folder name must match the sketch name, as provided).

With `arduino-cli`:

```bash
arduino-cli core install arduino:avr
arduino-cli lib install CheapStepper
arduino-cli compile --fqbn arduino:avr:uno firmware/WasteSegregator
```

## Execution instructions

1. Select **Arduino Uno** and the correct port, then upload.
2. Open the Serial Monitor at **9600 baud** to see the rain value, proximity state and IR state.
3. Place an item in front of the sensors. Check the printed rain value for a dry and a wet sample and adjust the `500` threshold in the sketch if your sensor needs it.

## Circuit diagram

![Circuit diagram](images/circuit-diagram.png)

Note: the report text and the diagram differ in a few places (buzzer pin, ULN2003 supply). The firmware is the reference; see [`docs/hardware.md`](docs/hardware.md).

## Testing and results

The authors report testing with metal (aluminium foil, nails), wet (fruit peels, tea bags) and dry (paper, plastic wrappers) items, and state a classification accuracy above 90%. No trial counts are published, and these results were not re-run when this repository was prepared. Details, including what was and was not verified, are in [`docs/testing.md`](docs/testing.md).

## Limitations

- Wet/dry classification relies on a single rain-sensor reading and a fixed threshold; it is sensitive to humidity and needs calibration.
- Mixed or ambiguous waste is not segregated reliably.
- The servo can jam on large or irregular objects.
- Blocking `delay()` calls: no sensing during a sorting cycle.
- Metal and IR checks are independent, so one object can trigger both sequences in the same pass.
- Prototype scale only; no enclosure, bin-full detection or fault handling.

## Future improvements (proposed, not implemented)

- Camera and machine-learning based classification.
- IoT connectivity for cloud data and mobile notifications.
- Load sensors for bin capacity monitoring.
- Voice or app control.
- Solar-powered operation.
- Non-blocking state-machine firmware, sensor averaging and debouncing.

## Author information

| Name | Role |
|------|------|
| Kedar Jagdale | Team member |
| Pranjali Khairnar | Team member |
| Tanmay Thalkar | Team member |

Guide: Prof. Neha Baburao Dumne, Department of Electronics & Telecommunication Engineering, Dhole Patil College of Engineering, Pune.

## License

Released under the [MIT License](LICENSE).
=======
# dry-wet-metal-waste-segregator
Arduino UNO waste segregator that sorts dry, wet and metal waste using IR, rain and inductive sensors, with stepper and servo actuation.
>>>>>>> 1127de27baf6aaa2f1d83a650a29d35d7b8a44fa
