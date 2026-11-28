# Hardware

Everything here is taken from the project report (Chapter 4, Appendix A) and the firmware.
Where the report and the firmware disagree, both are stated and the difference is flagged.

## Components

| # | Component | Role | Notes from the report |
|---|-----------|------|-----------------------|
| 1 | Arduino UNO (ATmega328P) | Main controller | 5 V logic |
| 2 | IR obstacle sensor module | Detects that an object has arrived | 3-pin module (OUT, GND, VCC) |
| 3 | Rain / moisture sensor (plate + comparator module) | Wet vs. dry decision | Analog output read on A0 (0-1023) |
| 4 | Inductive proximity sensor | Metal detection | 3-wire (brown VCC, blue GND, black signal); model not stated in the report |
| 5 | 28BYJ-48 stepper motor + ULN2003 driver board | Rotates the chute toward the wet / metal bin | Driven through the `CheapStepper` library |
| 6 | Servo (SG90 or MG90S) | Moves the flap/gate that releases the item | Signal on D7 |
| 7 | Buzzer | Audio feedback | See "Buzzer pin" below |
| 8 | 2 x 3.7 V Li-ion 18650 in series (about 7.4 V) | Power | Into the UNO barrel jack |

## Pin map (as used by the firmware)

| Signal | Arduino pin | Firmware definition |
|--------|-------------|---------------------|
| IR sensor OUT | D5 | `#define ir 5`, `pinMode(ir, INPUT)`; object present = LOW |
| Inductive proximity sensor signal | D6 | `#define proxi 6`, `INPUT_PULLUP`; metal present = LOW |
| Servo signal | D7 | `servo1.attach(7)` |
| ULN2003 IN1 / IN2 / IN3 / IN4 | D8 / D9 / D10 / D11 | `CheapStepper stepper(8, 9, 10, 11)` |
| Buzzer | D12 | `#define buzzer 12` |
| Rain sensor analog output (AO) | A0 | `#define rainSensor A0` |

## Power wiring (from the report)

- Two 18650 cells in series (about 7.4 V) feed the UNO barrel jack; the on-board regulator
  produces 5 V for the sensors and the servo.
- Sensors (IR, rain module, proximity sensor) and the servo take VCC from the UNO 5 V pin and
  share GND.

## Report vs. diagram vs. firmware: points to check on your own build

1. **Buzzer pin.** The firmware uses **D12**. Section 4.1.7 of the report says "Pin 4". The
   circuit diagram (`images/circuit-diagram.png`) appears to route the buzzer signal to the
   D12 area, which agrees with the firmware. This repository follows the firmware (D12).
2. **ULN2003 supply.** Section 4.1.2 of the report says ULN2003 VCC comes from the Arduino 5 V
   pin, while the Appendix says the 7.4 V battery powers the stepper motor, and the circuit
   diagram appears to connect the battery positive to the ULN2003 "5-12V" terminal. Check which
   you used, and the rated voltage of your 28BYJ-48 (commonly sold as a 5 V part), before powering it.
3. **Inductive sensor supply.** The report powers the proximity sensor from 5 V. Inductive
   sensors of this barrel-type form often specify a higher supply range, so confirm your sensor's
   datasheet. The report does not give the sensor's model number.
4. **Rain sensor direction.** The firmware treats a **higher** A0 reading as wetter
   (`rainValue < 500` means dry). Some rain-sensor modules read lower when wet. Print the raw
   value over Serial for a dry and a wet sample and adjust the threshold if needed.

## Images

- `images/block-diagram.png` - system block diagram (report Fig. 3.1)
- `images/circuit-diagram.png` - wiring diagram (report Fig. 4.1)
- `images/prototype.jpg` - photograph of the built prototype (report Fig. 5.1)
