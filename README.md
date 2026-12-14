# Gaming-OS

An experimental x86-64 operating system developed from scratch to explore low-level architecture and gaming-oriented performance.

## Project goals

- Develop a custom x86-64 kernel.
- Implement physical memory management.
- Explore CPU interrupts and task scheduling.
- Implement keyboard input and a basic command shell.
- Develop graphical output using a framebuffer.
- Create a simple interactive gaming demonstration.
- Measure and evaluate system performance.

## Technology stack

- C and x86-64 Assembly
- Limine boot protocol
- GNU Make and cross-compilation toolchain
- QEMU and GDB
- Git and GitHub

## Development status

Implemented in the current development branch:

- Limine boot and kernel entry.
- Custom GDT and IDT.
- CPU exception handling for divide error and invalid opcode.
- Serial diagnostics.
- PIC remapping and common IRQ dispatch.
- PIT timer driver and system tick counter (OS-09 implementation).
- Physical page allocator based on the Limine memory map (OS-10 implementation).
- Basic PS/2 keyboard input and ring buffer (OS-11 implementation).

These milestones are implemented but still require local build and QEMU runtime validation. They are not represented as fully tested until that validation is completed.

## Project timeline

Estimated duration: 5 months, with approximately 5–8 hours of development per week.

## License

This project is licensed under the MIT License.
