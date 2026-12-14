#include "exceptions.h"
#include <stdint.h>
#include "idt.h"

#define IDT_ENTRIES 256
#define KERNEL_CODE_SELECTOR 0x08
#define IDT_INTERRUPT_GATE 0x8E

struct idt_entry
{
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t type_attributes;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t reserved;
} __attribute__((packed));

struct idt_pointer
{
    uint16_t limit;
    uint64_t base;
} __attribute__((packed));

static struct idt_entry idt[IDT_ENTRIES]
    __attribute__((aligned(16)));

extern void idt_load(const struct idt_pointer *idt_ptr);
extern void idt_default_handler(void);

extern void isr0(void);
extern void isr6(void);
extern void irq0(void);
extern void irq1(void);
extern void irq2(void);
extern void irq3(void);
extern void irq4(void);
extern void irq5(void);
extern void irq6(void);
extern void irq7(void);
extern void irq8(void);
extern void irq9(void);
extern void irq10(void);
extern void irq11(void);
extern void irq12(void);
extern void irq13(void);
extern void irq14(void);
extern void irq15(void);

static void idt_set_entry(uint8_t vector, void (*handler)(void))
{
    uint64_t address = (uint64_t)handler;

    idt[vector].offset_low = (uint16_t)(address & 0xFFFF);
    idt[vector].selector = KERNEL_CODE_SELECTOR;
    idt[vector].ist = 0;
    idt[vector].type_attributes = IDT_INTERRUPT_GATE;
    idt[vector].offset_mid = (uint16_t)((address >> 16) & 0xFFFF);
    idt[vector].offset_high = (uint32_t)(address >> 32);
    idt[vector].reserved = 0;
}

void idt_init(void)
{
    __asm__ volatile ("cli" : : : "memory");

    struct idt_pointer idt_ptr;

    for (uint16_t i = 0; i < IDT_ENTRIES; i++)
    {
        idt_set_entry((uint8_t)i, idt_default_handler);
    }

    /* CPU exception handlers */
    idt_set_entry(0, isr0);
    idt_set_entry(6, isr6);

    /* Hardware IRQ handlers */
    idt_set_entry(0x20, irq0);
    idt_set_entry(0x21, irq1);
    idt_set_entry(0x22, irq2);
    idt_set_entry(0x23, irq3);
    idt_set_entry(0x24, irq4);
    idt_set_entry(0x25, irq5);
    idt_set_entry(0x26, irq6);
    idt_set_entry(0x27, irq7);
    idt_set_entry(0x28, irq8);
    idt_set_entry(0x29, irq9);
    idt_set_entry(0x2A, irq10);
    idt_set_entry(0x2B, irq11);
    idt_set_entry(0x2C, irq12);
    idt_set_entry(0x2D, irq13);
    idt_set_entry(0x2E, irq14);
    idt_set_entry(0x2F, irq15);

    idt_ptr.limit = sizeof(idt) - 1;
    idt_ptr.base = (uint64_t)&idt[0];

    idt_load(&idt_ptr);
}

void idt_read_state(struct idt_state *state)
{
    struct idt_pointer current_idt;

    __asm__ volatile ("sidt %0" : "=m"(current_idt));

    state->limit = current_idt.limit;
    state->base = current_idt.base;
}
