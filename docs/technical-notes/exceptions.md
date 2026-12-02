# CPU Exception Handling

## 1. Overview

Gaming OS implements an initial CPU exception handling mechanism for the x86-64 architecture.

The exception handling system is responsible for:
- Receiving CPU exceptions through the Interrupt Descriptor Table (IDT).
- Saving CPU register state.
- Identifying the exception vector.
- Printing diagnostic information through the COM1 serial port.
- Halting the kernel after an exception.

The current implementation supports two CPU exceptions:

| Vector | Exception | Description |
|---:|---|---|
| 0 | Divide Error (#DE) | Division by zero or quotient overflow |
| 6 | Invalid Opcode (#UD) | Execution of an invalid or unsupported instruction |

## 2. Implementation Files

| File | Responsibility |
|---|---|
| `kernel/include/exceptions.h` | Exception frame definition and dispatcher declaration |
| `kernel/arch/x86_64/exceptions.S` | Assembly exception stubs and common handler |
| `kernel/core/exceptions.c` | Exception identification and diagnostic output |
| `kernel/include/serial.h` | Serial driver interface |
| `kernel/drivers/serial.c` | COM1 serial communication |
| `kernel/arch/x86_64/idt.c` | Registration of exception handlers in the IDT |

## 3. Exception Handling Flow

The handling process follows this sequence:

1. The CPU detects an exception.
2. The CPU uses the corresponding IDT entry.
3. The assembly stub saves the exception vector and error-code slot.
4. The common assembly handler saves general-purpose registers.
5. The handler passes the stack frame to `exception_dispatcher()`.
6. The C dispatcher identifies the exception.
7. Diagnostic information is printed through COM1.
8. The kernel enters a controlled halt loop.

## 4. Exception Stack Frame

The exception frame is defined in `kernel/include/exceptions.h`.

It contains:
- General-purpose registers.
- Exception vector.
- Error-code slot.
- Instruction pointer (RIP).
- Code segment selector (CS).
- RFLAGS.

For the currently supported exceptions (#DE and #UD), the CPU does not push an error code automatically.

The assembly stubs therefore push a zero-valued placeholder to keep the stack layout consistent.

The current frame layout is designed for exceptions handled at the same privilege level without an IST stack switch. It is not yet a general-purpose frame for privilege transitions or all exception types.

## 5. Supported Exceptions

### Divide Error (#DE)

- Vector: 0
- Error code: not provided by the CPU.
- Handler: `isr0`.
- Test: an explicit `divq` instruction with a zero divisor.

### Invalid Opcode (#UD)

- Vector: 6
- Error code: not provided by the CPU.
- Handler: `isr6`.
- Test: the `ud2` instruction.

## 6. Serial Diagnostics

The exception dispatcher prints the following information through COM1:

- Exception name.
- Exception vector.
- Error-code slot.
- RIP.
- CS.
- RFLAGS.
- RAX and RBX.

After printing the diagnostic information, the kernel halts using `cli` and `hlt`.

## 7. QEMU Testing

The implementation was tested in QEMU using the serial console.

### Invalid Opcode (#UD)

Expected and observed:
- Exception: `Invalid Opcode (#UD)`
- Vector: `0x0000000000000006`
- Error code: `0x0000000000000000`
- Kernel halted successfully.

### Divide Error (#DE)

Expected and observed:
- Exception: `Divide Error (#DE)`
- Vector: `0x0000000000000000`
- Error code: `0x0000000000000000`
- Kernel halted successfully.

### Normal Boot

After removing the temporary exception tests, the kernel booted successfully and reached:

`Gaming OS: first boot milestone reached!`

No exception was triggered during normal boot.

## 8. Current Limitations

The current implementation is an initial exception handling system.

Not yet implemented:
- Dedicated handlers for all CPU exceptions.
- Correct handling of exceptions where the CPU pushes an error code, such as #DF, #GP and #PF.
- Detailed page fault diagnostics.
- Stack trace generation.
- Kernel recovery after an exception.
- Interrupt handling for external hardware devices.

The current exception dispatcher intentionally halts the kernel after an exception.

## 9. Status

**Implemented and tested in QEMU:**
- Common exception handling path.
- #DE handler (vector 0).
- #UD handler (vector 6).
- CPU register state preservation.
- COM1 diagnostic output.
- Controlled kernel halt.
- Normal boot without test exceptions.
