#include <stdint.h>
#include "timer.h"
#include "irq.h"
#include "pit.h"
#include "pic.h"

static volatile uint64_t ticks = 0;

static void timer_handler(void)
{
    ticks++;
}

void timer_init(uint32_t frequency)
{
    if (frequency == 0)
    {
        return;
    }

    irq_register_handler(0, timer_handler);
    pit_init(frequency);
    pic_unmask_irq(0);
}

uint64_t timer_get_ticks(void)
{
    return ticks;
}
