# Latte Clicker

Latte Clicker is a 3D-printed coffee-cup fidget clicker that acts as a small USB keyboard. Each press sends a different humorous phrase to the currently focused application.

The project includes the Arduino sketch, a Fusion 360 CAD model, and photos of the printed prototype.

## Hardware

- A Seeeduino Xiao M0 or Seeeduino Xiao RP2040. They have the same form factor.
- A standard Cherry MX keyboard switch.
- The 3D-printed coffee-cup enclosure.

For RP2040 boards, the sketch is configured for the pin 1 on both dev boards. `INPUT_PULLUP` makes an unpressed switch read high and a press read low.

## Behavior

- Debounces the button for 40 ms
- Prevents repeat presses for 250 ms
- Types the next phrase in sequence
- Starts a new line after each phrase
- Supports ASCII letters, punctuation, Shift-modified characters, and Enter

## Setup

1. Open `fidget-clickers.ino` in the Arduino IDE.
2. Install board support for Seeeduino boards. Board manager URL: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
3. Select the board and USB port.
4. Build and upload the sketch.
5. Connect the button between pin 1 and ground.
6. Focus a text field and press the button.

To change the messages, edit `PHRASES` near the top of the sketch. To adjust switch behavior, change `DEBOUNCE_MS` and `COOLDOWN_MS`.

## Files

- `fidget-clickers.ino` - Arduino firmware
- `latte-clicker.f3d` - Fusion 360 design
- `IMG_0950.jpeg`, `IMG_0952.jpeg`, `IMG_0953.jpeg` - Prototype photos

## Prototype

![Latte clicker body](IMG_0950.jpeg)

![Latte clicker variants](IMG_0952.jpeg)

![Latte clicker detail](IMG_0953.jpeg)
