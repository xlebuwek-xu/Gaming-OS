.section .text

.extern exception_dispatcher

.global isr0
.type isr0, @function

isr0:
    pushq $0
    pushq $0
    jmp exception_common

.size isr0, .-isr0


.global isr6
.type isr6, @function

isr6:
    pushq $0
    pushq $6
    jmp exception_common

.size isr6, .-isr6


.type exception_common, @function

exception_common:
    pushq %rax
    pushq %rcx
    pushq %rdx
    pushq %rbx
    pushq %rbp
    pushq %rsi
    pushq %rdi

    pushq %r8
    pushq %r9
    pushq %r10
    pushq %r11
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15

    movq %rsp, %rdi

    andq $-16, %rsp
    cld

    call exception_dispatcher

    ud2

.size exception_common, .-exception_common

.section .note.GNU-stack,"",@progbits
