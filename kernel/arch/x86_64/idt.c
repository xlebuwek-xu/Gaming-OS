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
    idt_set_entry(0, isr0);  // Divide Error (#DE)
    idt_set_entry(6, isr6);  // Invalid Opcode (#UD)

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
