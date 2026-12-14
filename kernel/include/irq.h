#ifndef IRQ_H
#define IRQ_H

#include <stdint.h>

typedef void (*irq_handler_t)(void);

void irq_register_handler(uint8_t irq, irq_handler_t handler);
void irq_dispatcher(uint64_t irq);

#endif
