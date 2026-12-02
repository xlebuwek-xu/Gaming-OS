#ifndef IDT_H
#define IDT_H

#include <stdint.h>

struct idt_state
{
    uint16_t limit;
    uint64_t base;
};

void idt_init(void);
void idt_read_state(struct idt_state *state);

#endif
