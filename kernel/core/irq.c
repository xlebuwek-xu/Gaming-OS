#include <stdint.h>
#include "irq.h"
#include "pic.h"

static irq_handler_t irq_handlers[16] = {0};

void irq_register_handler(uint8_t irq, irq_handler_t handler)
{
    if (irq >= 16)
    {
        return;
    }

    irq_handlers[irq] = handler;
}

void irq_dispatcher(uint64_t irq)
{
    if (irq >= 16)
    {
        return;
    }

    if (irq_handlers[irq] != 0)
    {
        irq_handlers[irq]();
    }

    pic_send_eoi((uint8_t)irq);
}
