# Arduino Stopwatch

A one-button stopwatch built with an Arduino Uno and a 4-digit 7-segment display. It counts in tenths of a second, up to 999.9 seconds.

## Demo

[Watch the video demo](https://example.com/your-video-link)

<!-- Replace the link above with your own video URL -->

## How to use it

| Press | What happens |
|---|---|
| 1st | Starts the stopwatch |
| 2nd | Pauses it and holds the time on the display |
| 3rd | Resets it to `0.0` |

Each action happens when you let go of the button.

## Parts

- Arduino Uno
- 4-digit 7-segment display, common anode, 12 pins
- 4 resistors (330 Ω to 1 kΩ), one for each digit pin
- Push button
- Breadboard and jumper wires

## Wiring

Display pin numbers are for the common 12-pin layout. With the decimal points at the bottom right, pin 1 is at the bottom left and the numbers run counterclockwise. Check your display's datasheet, as some use a different layout.

| Display pin | Function | Arduino pin |
|---|---|---|
| 12 | Digit 1 | 2, through a resistor |
| 9 | Digit 2 | 3, through a resistor |
| 8 | Digit 3 | 4, through a resistor |
| 6 | Digit 4 | 5, through a resistor |
| 11 | Segment A | 6 |
| 7 | Segment B | 7 |
| 4 | Segment C | 8 |
| 2 | Segment D | 9 |
| 1 | Segment E | 10 |
| 10 | Segment F | 12 |
| 5 | Segment G | 11 |
| 3 | Decimal point | 13 |

Connect the button between **A0** and **GND**. It doesn't need a resistor, because the code turns on the Arduino's internal pull-up.

## Setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In the IDE, go to **Tools > Manage Libraries**, search for **SevSeg**, and install it.
3. Wire everything up with the USB cable unplugged.
4. Open the `.ino` file, select your board and port, and click **Upload**.

If you have a common cathode display, change `COMMON_ANODE` to `COMMON_CATHODE` in `setup()`.

## How it works

The stopwatch is always in one of three modes:

| Mode | State | Next press |
|---|---|---|
| 0 | Ready | Saves the start time and begins counting |
| 1 | Running | Saves the elapsed time and pauses |
| 2 | Paused | Clears the time and goes back to ready |

- **Timing:** `millis()` gives the time since the Arduino turned on. Subtracting the saved start time gives the elapsed time, and dividing by 100 turns it into tenths of a second.
- **Button:** The code compares the button's current reading with the previous one, so holding it down only counts as one press.
- **Display:** All four digits share the same segment wires. The SevSeg library switches between segments so quickly that they all appear lit at once. This is why the code avoids `delay()`, which would interrupt it.

## Ideas for later

- Debounce the button, so that one press can't be counted twice
- Resume after a pause, with a long press to reset
- Add a buzzer
- Add a countdown timer mode
