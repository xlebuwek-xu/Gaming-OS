#include "gdt.h"
#include "idt.h"
#include "keyboard.h"
#include "pic.h"
#include "pmm.h"
#include "serial.h"
#include "timer.h"
#include <stdint.h>
#include <stddef.h>
#include "limine.h"

__attribute__((used, section(".limine_requests_start"), aligned(8)))
static volatile uint64_t requests_start_marker[] =
    LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests"), aligned(8)))
static volatile uint64_t base_revision[] =
    LIMINE_BASE_REVISION(3);

__attribute__((used, section(".limine_requests"), aligned(8)))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
    .response = NULL
};

__attribute__((used, section(".limine_requests"), aligned(8)))
static volatile struct limine_memmap_request memory_map_request = {
    .id = LIMINE_MEMMAP_REQUEST_ID,
    .revision = 0,
    .response = NULL
};

__attribute__((used, section(".limine_requests_end"), aligned(8)))
static volatile uint64_t requests_end_marker[] =
    LIMINE_REQUESTS_END_MARKER;

static void kernel_halt(void)
{
    __asm__ volatile ("cli" : : : "memory");
    for (;;)
    {
        __asm__ volatile ("hlt");
    }
}

void kernel_main(void)
{
    __asm__ volatile ("cli" : : : "memory");
    serial_init();
    serial_write_string("\nGaming OS: kernel started!\n");

    if (!LIMINE_BASE_REVISION_SUPPORTED(base_revision))
    {
        serial_write_string("ERROR: Unsupported Limine base revision.\n");
        kernel_halt();
    }

    serial_write_string("Limine base revision: supported.\n");

    serial_write_string("GDT: loading custom GDT...\n");
    gdt_init();
    serial_write_string("GDT: loaded successfully.\n");

    struct gdt_state gdt_state;
    gdt_read_state(&gdt_state);
    serial_write_string("GDT: GDTR base = 0x");
    serial_write_hex(gdt_state.base);
    serial_write_string(", limit = 0x");
    serial_write_hex(gdt_state.limit);
    serial_write_string("\n");

    serial_write_string("IDT: loading interrupt descriptor table...\n");
    idt_init();
    serial_write_string("IDT: loaded successfully.\n");

    struct idt_state idt_state;
    idt_read_state(&idt_state);
    serial_write_string("IDT: IDTR base = 0x");
    serial_write_hex(idt_state.base);
    serial_write_string(", limit = 0x");
    serial_write_hex(idt_state.limit);
    serial_write_string("\n");

    serial_write_string("PIC: initializing Programmable Interrupt Controller...\n");
    pic_init();
    serial_write_string("PIC: initialized; all IRQs are masked.\n");

    serial_write_string("PMM: initializing from Limine memory map...\n");
    if (memory_map_request.response == NULL ||
        !pmm_init(memory_map_request.response))
    {
        serial_write_string("ERROR: physical memory manager initialization failed.\n");
        kernel_halt();
    }

    struct pmm_stats initial_memory_stats;
    pmm_get_stats(&initial_memory_stats);
    serial_write_string("PMM: managed pages = ");
    serial_write_hex(initial_memory_stats.managed_pages);
    serial_write_string(", free pages = ");
    serial_write_hex(initial_memory_stats.free_pages);
    serial_write_string("\n");

    uint64_t test_page = pmm_alloc_page();
    if (test_page == 0 || !pmm_free_page(test_page))
    {
        serial_write_string("ERROR: PMM allocation/free self-test failed.\n");
        kernel_halt();
    }

    struct pmm_stats final_memory_stats;
    pmm_get_stats(&final_memory_stats);
    if (final_memory_stats.free_pages != initial_memory_stats.free_pages)
    {
        serial_write_string("ERROR: PMM free-page count was not restored.\n");
        kernel_halt();
    }
    serial_write_string("PMM: allocate/free self-test passed.\n");

    serial_write_string("Timer: configuring PIT at 1000 Hz...\n");
    timer_init(1000);
    serial_write_string("Timer: IRQ0 enabled.\n");

    serial_write_string("Keyboard: initializing PS/2 controller...\n");
    if (keyboard_init())
    {
        serial_write_string("Keyboard: IRQ1 enabled; type to echo characters.\n");
    }
    else
    {
        serial_write_string("Keyboard: controller unavailable; input disabled.\n");
    }

    serial_write_string("Gaming OS: OS-09, OS-10 and OS-11 initialization complete.\n");
    serial_write_string("System is running.\n");

    __asm__ volatile ("sti" : : : "memory");

    uint64_t last_reported_tick = 0;

    for (;;)
    {
        int character = keyboard_getchar();
        if (character >= 0)
        {
            serial_write_char((char)character);
        }

        uint64_t current_ticks = timer_get_ticks();
        if (current_ticks - last_reported_tick >= 1000)
        {
            last_reported_tick += 1000;
            serial_write_string("\nTimer: ticks = ");
            serial_write_hex(current_ticks);
            serial_write_string("\n");
        }

        __asm__ volatile ("hlt");
    }
}
