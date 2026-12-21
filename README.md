# simon-says-arduino
Arduino Uno Simon Says game in C++ with 4 LEDs, 4 buttons, a passive buzzer with a unique tone per color, and a 16x2 LCD showing level progress. Built through UF IEEE Open Project Space.

# Simon Says (Arduino Uno)

A Simon Says memory game built on an Arduino Uno. Four LEDs flash a growing pattern, and the player repeats it with four buttons. Each color has its own buzzer tone, and a 16x2 LCD tracks the player's level.

Built through UF IEEE Open Project Space.

**Demo video:** https://youtube.com/shorts/Mnmeh3ImHgg

## Features

- 4 colored LEDs (red, blue, yellow, green) with 4 matching pushbuttons
- A different buzzer tone for each color
- A pattern that grows by one step every round
- Level system: every 5 correct rounds is one level, shown on the LCD
- Win by completing level 20 (100 correct rounds), which triggers a victory light show and tune
- Game-over sequence: all LEDs flash 3 times, with a message on the LCD and serial monitor

## How to Play

1. Press any button to start.
2. Watch the LED pattern.
3. Repeat the pattern by pressing the matching buttons in order.
4. Each round adds one more step to the pattern.
5. Complete level 20 to win. One wrong press ends the game.

## Hardware

- Arduino Uno R3
- 4 LEDs (red, blue, yellow, green) with current-limiting resistors [value: TBD]
- 4 pushbuttons
- Passive buzzer
- 1602A 16x2 character LCD (16-pin parallel interface)
- Potentiometer for LCD contrast [value: TBD]
- 220 Ω resistor for the LCD backlight
- Breadboard and jumper wires

## Pin Assignments

| Part | Arduino pin |
|---|---|
| Red LED | 2 |
| Blue LED | 3 |
| Yellow LED | 4 |
| Green LED | 5 |
| Red button | 6 |
| Blue button | 7 |
| Yellow button | 8 |
| Green button | 9 |
| Buzzer | 10 |
| LCD RS | 11 |
| LCD E | 12 |
| LCD D4 | A0 |
| LCD D5 | A1 |
| LCD D6 | A2 |
| LCD D7 | A3 |

**Wiring notes**

- Each button connects its pin to ground when pressed. The code uses `INPUT_PULLUP`, so no external pull-up resistors are needed.
- LCD RW is tied to GND, and LCD contrast (V0) comes from the potentiometer.
- The LCD runs in 4-bit mode, so data pins D0-D3 are left unconnected.
- The LCD backlight is powered through a 220 Ω resistor.

## Game Details

- **Pattern flash:** 500 ms, with a 100 ms gap between flashes
- **Button feedback:** 250 ms
- **Tones:** red 262 Hz, blue 330 Hz, yellow 392 Hz, green 523 Hz
- **Victory sequence:** an LED chase through the four colors three times, then all LEDs flash with a high tone

## Code Overview

- `blink()` lights one LED and plays its tone
- `readButton()` waits for a press and returns which button it was
- `checkInput()` compares the player's press to the expected one
- `loop()` runs each round, counts correct rounds, and tracks levels
- `gameOver()` and `victory()` handle the two endings

## A Challenge I Solved

My first level counter treated every button press as a correct round, so levels went up far too fast. A wrong press could even be counted before the game registered the loss.

The fix was moving the counter out of the input loop so it only increases after the player enters a full pattern correctly. Tracing the code one round at a time showed the problem, and it taught me how much the placement of a line inside nested loops matters.

## Build and Upload

1. Wire the circuit using the pin table above.
2. Open the sketch in Arduino IDE (developed with version 2.3.11).
3. The code uses the built-in `LiquidCrystal` library, so nothing extra needs to be installed.
4. Select the Arduino Uno board and port, then upload.
5. Open the Serial Monitor at 9600 baud to see the game messages.

## Planned

- A wiring schematic

## Credits

Starter code and project outline provided by UF IEEE Open Project Space (Lecture 5 project). Additions beyond the starter: buzzer tones, 16x2 LCD display, level system, and victory sequence.

## Contact

Luis, University of Florida, Electrical Engineering
LinkedIn: https://www.linkedin.com/in/luis-rigau-s/
