#include <stdint.h>
#include "pit.h"

#define PIT_COMMAND 0x43
#define PIT_CHANNEL0 0x40
#define PIT_BASE_FREQUENCY 1193182

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

void pit_init(uint32_t frequency)
{
    if (frequency == 0)
    {
        return;
    }

    uint32_t divisor = PIT_BASE_FREQUENCY / frequency;

    if (divisor == 0 || divisor > 65535)
    {
        return;
    }

    // Channel 0, low/high byte, square wave mode.
    outb(PIT_COMMAND, 0x36);

    // Send divisor: low byte first, then high byte.
    outb(PIT_CHANNEL0, (uint8_t)(divisor & 0xFF));
    outb(PIT_CHANNEL0, (uint8_t)((divisor >> 8) & 0xFF));
}
