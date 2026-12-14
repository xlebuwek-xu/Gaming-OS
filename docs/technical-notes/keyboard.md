# OS-11: PS/2 keyboard input

## Overview

The keyboard driver configures the legacy PS/2 controller, enables the first port and registers an IRQ1 handler. The PIC maps IRQ1 to IDT vector 0x21.

The interrupt handler reads the keyboard controller data port and translates Set 1 make codes into ASCII. Key-release codes update modifier state but are not added to the input queue.

## Supported input

- Letters A–Z with Shift and Caps Lock.
- Number-row digits and shifted symbols.
- Common punctuation.
- Space, Enter, Tab and Backspace.

Extended keys and non-US keyboard layouts are not implemented yet. The driver uses a 127-character effective ring buffer; new input is dropped if the buffer is full.

## API

- keyboard_init(): configures the controller, registers IRQ1 and unmasks it.
- keyboard_getchar(): returns the next buffered character, or -1 when the queue is empty.

The interrupt handler does not print or perform blocking serial I/O. It only reads the scancode and updates the ring buffer. The main kernel loop consumes characters and echoes them to the serial console.

## Validation

In QEMU, verify that normal and shifted keys, Caps Lock, Enter and Backspace produce the expected characters. Confirm that the timer continues to tick while keyboard input is received.
