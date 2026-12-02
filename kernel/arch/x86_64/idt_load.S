.section .text

.global idt_load
.type idt_load, @function

idt_load:
    lidt (%rdi)
    ret

.size idt_load, .-idt_load


.global idt_default_handler
.type idt_default_handler, @function

idt_default_handler:
    cli

1:
    hlt
    jmp 1b

.size idt_default_handler, .-idt_default_handler


.section .note.GNU-stack,"",@progbits
