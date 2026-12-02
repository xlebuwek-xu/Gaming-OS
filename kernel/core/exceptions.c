#include "exceptions.h"
#include "serial.h"

static const char *exception_name(uint64_t vector)
{
    switch (vector)
    {
        case 0:
            return "Divide Error (#DE)";

        case 6:
            return "Invalid Opcode (#UD)";

        default:
            return "Unknown Exception";
    }
}

void exception_dispatcher(struct exception_frame *frame)
{
    serial_write_string("\n");
    serial_write_string("================================\n");
    serial_write_string("KERNEL EXCEPTION\n");
    serial_write_string("================================\n");

    serial_write_string("Exception: ");
    serial_write_string(exception_name(frame->vector));
    serial_write_string("\n");

    serial_write_string("Vector: 0x");
    serial_write_hex(frame->vector);
    serial_write_string("\n");

    serial_write_string("Error code: 0x");
    serial_write_hex(frame->error_code);
    serial_write_string("\n");

    serial_write_string("RIP: 0x");
    serial_write_hex(frame->rip);
    serial_write_string("\n");

    serial_write_string("CS: 0x");
    serial_write_hex(frame->cs);
    serial_write_string("\n");

    serial_write_string("RFLAGS: 0x");
    serial_write_hex(frame->rflags);
    serial_write_string("\n");

    serial_write_string("RAX: 0x");
    serial_write_hex(frame->rax);
    serial_write_string("\n");

    serial_write_string("RBX: 0x");
    serial_write_hex(frame->rbx);
    serial_write_string("\n");

    serial_write_string("Kernel halted.\n");

    for (;;)
    {
        __asm__ volatile ("cli; hlt");
    }
}
