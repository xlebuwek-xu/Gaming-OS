#include "pic.h"
#include "serial.h"
#include "idt.h"
#include <stdint.h>
#include <stddef.h>
#include "limine.h"
#include "gdt.h"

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

__attribute__((used, section(".limine_requests_end"), aligned(8)))
static volatile uint64_t requests_end_marker[] =
    LIMINE_REQUESTS_END_MARKER;


void kernel_main(void)
{
    serial_init();

    serial_write_string("\nGaming OS: kernel started!\n");

    if (!LIMINE_BASE_REVISION_SUPPORTED(base_revision))
    {
        serial_write_string("ERROR: Unsupported Limine base revision.\n");

        for (;;)
        {
            __asm__ volatile ("hlt");
        }
    }

    serial_write_string("Limine base revision: supported.\n");
    serial_write_string("GDT: loading custom GDT...\n");
    gdt_init();
    serial_write_string("GDT: custom GDT loaded successfully.\n");

    struct gdt_state gdt_state;
    gdt_read_state(&gdt_state);

    serial_write_string("GDT: GDTR base = 0x");
    serial_write_hex(gdt_state.base);
    serial_write_string("\n");

    serial_write_string("GDT: GDTR limit = 0x");
    serial_write_hex(gdt_state.limit);
    serial_write_string("\n");

    serial_write_string("GDT: CS = 0x");
    serial_write_hex(gdt_state.cs);
    serial_write_string("\n");

    serial_write_string("GDT: DS = 0x");
    serial_write_hex(gdt_state.ds);
    serial_write_string("\n");

    serial_write_string("GDT: ES = 0x");
    serial_write_hex(gdt_state.es);
    serial_write_string("\n");

    serial_write_string("GDT: SS = 0x");
    serial_write_hex(gdt_state.ss);
    serial_write_string("\n");
    serial_write_string("IDT: loading interrupt descriptor table...\n");
    idt_init();
    serial_write_string("IDT: loaded successfully.\n");
    serial_write_string("PIC: initializing Programmable Interrupt Controller...\n");
    pic_init();
    serial_write_string("PIC: initialized successfully. All IRQs are masked.\n");
    struct idt_state idt_state;
    idt_read_state(&idt_state);

    serial_write_string("IDT: IDTR base = 0x");
    serial_write_hex(idt_state.base);
    serial_write_string("\n");

    serial_write_string("IDT: IDTR limit = 0x");
    serial_write_hex(idt_state.limit);
    serial_write_string("\n");
    serial_write_string("Gaming OS: first boot milestone reached!\n");
    for (;;)
    {
        __asm__ volatile ("hlt");
    }
}
