#include <stdbool.h>
#include <stdint.h>
#include "irq.h"
#include "keyboard.h"
#include "pic.h"

#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_STATUS_PORT 0x64
#define KEYBOARD_COMMAND_PORT 0x64
#define KEYBOARD_BUFFER_SIZE 128

static volatile char input_buffer[KEYBOARD_BUFFER_SIZE];
static volatile uint32_t buffer_head;
static volatile uint32_t buffer_tail;
static bool left_shift;
static bool right_shift;
static bool caps_lock;
static bool extended_scancode;

static const char keymap[128] = {
    [0x02] = '1', [0x03] = '2', [0x04] = '3', [0x05] = '4',
    [0x06] = '5', [0x07] = '6', [0x08] = '7', [0x09] = '8',
    [0x0A] = '9', [0x0B] = '0', [0x0C] = '-', [0x0D] = '=',
    [0x0E] = '\b', [0x0F] = '\t',
    [0x10] = 'q', [0x11] = 'w', [0x12] = 'e', [0x13] = 'r',
    [0x14] = 't', [0x15] = 'y', [0x16] = 'u', [0x17] = 'i',
    [0x18] = 'o', [0x19] = 'p', [0x1A] = '[', [0x1B] = ']',
    [0x1C] = '\n',
    [0x1E] = 'a', [0x1F] = 's', [0x20] = 'd', [0x21] = 'f',
    [0x22] = 'g', [0x23] = 'h', [0x24] = 'j', [0x25] = 'k',
    [0x26] = 'l', [0x27] = ';', [0x28] = '\'', [0x29] = '`',
    [0x2B] = '\\',
    [0x2C] = 'z', [0x2D] = 'x', [0x2E] = 'c', [0x2F] = 'v',
    [0x30] = 'b', [0x31] = 'n', [0x32] = 'm', [0x33] = ',',
    [0x34] = '.', [0x35] = '/', [0x39] = ' '
};

static const char shifted_keymap[128] = {
    [0x02] = '!', [0x03] = '@', [0x04] = '#', [0x05] = '$',
    [0x06] = '%', [0x07] = '^', [0x08] = '&', [0x09] = '*',
    [0x0A] = '(', [0x0B] = ')', [0x0C] = '_', [0x0D] = '+',
    [0x0E] = '\b', [0x0F] = '\t',
    [0x10] = 'Q', [0x11] = 'W', [0x12] = 'E', [0x13] = 'R',
    [0x14] = 'T', [0x15] = 'Y', [0x16] = 'U', [0x17] = 'I',
    [0x18] = 'O', [0x19] = 'P', [0x1A] = '{', [0x1B] = '}',
    [0x1C] = '\n',
    [0x1E] = 'A', [0x1F] = 'S', [0x20] = 'D', [0x21] = 'F',
    [0x22] = 'G', [0x23] = 'H', [0x24] = 'J', [0x25] = 'K',
    [0x26] = 'L', [0x27] = ':', [0x28] = '"', [0x29] = '~',
    [0x2B] = '|',
    [0x2C] = 'Z', [0x2D] = 'X', [0x2E] = 'C', [0x2F] = 'V',
    [0x30] = 'B', [0x31] = 'N', [0x32] = 'M', [0x33] = '<',
    [0x34] = '>', [0x35] = '?', [0x39] = ' '
};

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static bool wait_input_clear(void)
{
    for (uint32_t i = 0; i < 100000; i++)
    {
        if ((inb(KEYBOARD_STATUS_PORT) & 0x02) == 0)
        {
            return true;
        }
    }
    return false;
}

static bool wait_output_full(void)
{
    for (uint32_t i = 0; i < 100000; i++)
    {
        if ((inb(KEYBOARD_STATUS_PORT) & 0x01) != 0)
        {
            return true;
        }
    }
    return false;
}

static void keyboard_buffer_push(char character)
{
    uint32_t next = (buffer_head + 1) % KEYBOARD_BUFFER_SIZE;
    if (next == buffer_tail)
    {
        return;
    }

    input_buffer[buffer_head] = character;
    buffer_head = next;
}

static void keyboard_handle_scancode(uint8_t scancode)
{
    if (scancode == 0xE0)
    {
        extended_scancode = true;
        return;
    }

    if (extended_scancode)
    {
        extended_scancode = false;
        return;
    }

    bool released = (scancode & 0x80) != 0;
    uint8_t code = scancode & 0x7F;

    if (code == 0x2A)
    {
        left_shift = !released;
        return;
    }
    if (code == 0x36)
    {
        right_shift = !released;
        return;
    }
    if (code == 0x3A && !released)
    {
        caps_lock = !caps_lock;
        return;
    }
    if (released)
    {
        return;
    }

    bool shift = left_shift || right_shift;
    char base = keymap[code];
    bool is_letter = base >= 'a' && base <= 'z';
    char character;

    if (is_letter)
    {
        character = (shift != caps_lock) ? shifted_keymap[code] : base;
    }
    else
    {
        character = shift ? shifted_keymap[code] : base;
    }

    if (character != 0)
    {
        keyboard_buffer_push(character);
    }
}

static void keyboard_irq_handler(void)
{
    if ((inb(KEYBOARD_STATUS_PORT) & 0x01) != 0)
    {
        keyboard_handle_scancode(inb(KEYBOARD_DATA_PORT));
    }
}

bool keyboard_init(void)
{
    buffer_head = 0;
    buffer_tail = 0;
    left_shift = false;
    right_shift = false;
    caps_lock = false;
    extended_scancode = false;

    irq_register_handler(1, keyboard_irq_handler);

    if (!wait_input_clear())
    {
        return false;
    }
    outb(KEYBOARD_COMMAND_PORT, 0xAD);

    if (!wait_input_clear())
    {
        return false;
    }
    outb(KEYBOARD_COMMAND_PORT, 0x20);

    if (!wait_output_full())
    {
        return false;
    }
    uint8_t configuration = inb(KEYBOARD_DATA_PORT);

    configuration |= 0x41;
    configuration &= (uint8_t)~0x10;

    if (!wait_input_clear())
    {
        return false;
    }
    outb(KEYBOARD_COMMAND_PORT, 0x60);

    if (!wait_input_clear())
    {
        return false;
    }
    outb(KEYBOARD_DATA_PORT, configuration);

    if (!wait_input_clear())
    {
        return false;
    }
    outb(KEYBOARD_COMMAND_PORT, 0xAE);

    if (!wait_input_clear())
    {
        return false;
    }
    outb(KEYBOARD_DATA_PORT, 0xF4);

    if (!wait_output_full() || inb(KEYBOARD_DATA_PORT) != 0xFA)
    {
        return false;
    }

    pic_unmask_irq(1);
    return true;
}

int keyboard_getchar(void)
{
    if (buffer_tail == buffer_head)
    {
        return -1;
    }

    char character = input_buffer[buffer_tail];
    buffer_tail = (buffer_tail + 1) % KEYBOARD_BUFFER_SIZE;
    return (unsigned char)character;
}
