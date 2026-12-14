#include <stdint.h>
#include "pic.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
static inline uint8_t inb(uint16_t port)
{
    uint8_t value;

    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));

    return value;
}
static void io_wait(void)
{
    outb(0x80, 0);
}

void pic_init(void)
{
    // Start initialization
    outb(PIC1_COMMAND, 0x11);
    io_wait();
    outb(PIC2_COMMAND, 0x11);
    io_wait();

    // Remap IRQ vectors
    outb(PIC1_DATA, 0x20);
    io_wait();
    outb(PIC2_DATA, 0x28);
    io_wait();

    // Configure master/slave connection
    outb(PIC1_DATA, 0x04);
    io_wait();
    outb(PIC2_DATA, 0x02);
    io_wait();

    // Set 8086 mode
    outb(PIC1_DATA, 0x01);
    io_wait();
    outb(PIC2_DATA, 0x01);
    io_wait();

    // Mask all IRQs for now
    outb(PIC1_DATA, 0xFF);
    outb(PIC2_DATA, 0xFF);
}
void pic_send_eoi(uint8_t irq)
{
    if (irq >= 16)
    {
        return;
    }

    // Send EOI to slave PIC if IRQ came from it.
    if (irq >= 8)
    {
        outb(PIC2_COMMAND, 0x20);
    }

    // Always send EOI to master PIC.
    outb(PIC1_COMMAND, 0x20);
}
void pic_unmask_irq(uint8_t irq)
{
    if (irq >= 16)
    {
        return;
    }

    if (irq < 8)
    {
        uint8_t mask = inb(PIC1_DATA);
        mask &= (uint8_t)~(1U << irq);
        outb(PIC1_DATA, mask);
    }
    else
    {
        uint8_t mask = inb(PIC2_DATA);
        mask &= (uint8_t)~(1U << (irq - 8));
        outb(PIC2_DATA, mask);

        // Unmask cascade IRQ2 on master PIC.
        uint8_t master_mask = inb(PIC1_DATA);
        master_mask &= (uint8_t)~(1U << 2);
        outb(PIC1_DATA, master_mask);
    }
}
