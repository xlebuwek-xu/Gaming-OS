# OS-09: PIT timer and IRQ0

## Overview

The kernel programs the 8253/8254-compatible Programmable Interval Timer (PIT), channel 0, in square-wave mode. The requested frequency is converted to a divisor using the PIT input frequency of approximately 1,193,182 Hz.

The PIC is remapped so hardware IRQs use vectors 0x20–0x2F. IRQ0 therefore arrives at IDT vector 0x20 and enters the common assembly IRQ stub.

## Interrupt flow

1. The IRQ0 assembly stub pushes a synthetic error code and IRQ number.
2. The common stub saves general-purpose registers, aligns the stack and calls irq_dispatcher().
3. The registered timer handler increments a 64-bit tick counter.
4. The dispatcher sends EOI to the master PIC.
5. The assembly stub restores the interrupted state and returns with iretq.

The timer is configured at 1000 Hz. Interrupts remain disabled during kernel initialization and are enabled only after the IDT, PIC, timer and keyboard handlers are ready.

## API

- timer_init(frequency): registers IRQ0, programs the PIT and unmasks IRQ0.
- timer_get_ticks(): returns the number of delivered timer interrupts.

The tick counter measures timer interrupts, not wall-clock time. Its accuracy depends on PIT hardware and interrupt delivery.

## Validation

The implementation is prepared for QEMU validation. Confirm that the counter advances and that the kernel continues running under repeated timer interrupts before treating this milestone as tested.
