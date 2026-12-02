# Interrupt Descriptor Table (IDT)

## 1. Overview

The Interrupt Descriptor Table (IDT) is a data structure used by x86-64 processors to determine which handler should be executed when an interrupt or exception occurs.

Each IDT entry describes a handler and contains information such as its address, code segment selector and gate attributes.

In Gaming OS, the IDT provides the initial infrastructure for handling CPU exceptions and hardware interrupts.

## 2. IDT Structure

The current IDT contains 256 entries.

In 64-bit mode, each IDT entry occupies 16 bytes.

| Property | Value |
|---|---|
| Number of entries | 256 |
| Entry size | 16 bytes |
| Total size | 4096 bytes |
| IDTR limit | 4095 (`0xFFF`) |

The current implementation configures all 256 entries to point to a common default handler.

## 3. IDT Registers

The IDTR register stores:

- Base address of the IDT.
- Limit of the IDT (table size minus one).

The `LIDT` instruction loads IDTR with the address and limit of the new table.

The `SIDT` instruction reads the current IDTR value for verification.

## 4. Implementation

The IDT implementation consists of:

- `kernel/include/idt.h` — IDT interface and diagnostic state structure.
- `kernel/arch/x86_64/idt.c` — IDT entry structure, table initialization and IDTR state-reading function.
- `kernel/arch/x86_64/idt_load.S` — Assembly routines for loading IDTR and the default handler.
- `kernel/core/kernel.c` — Calls IDT initialization and prints diagnostic information through the serial port.

Each IDT entry contains:

- Handler address split into offset fields.
- Kernel code segment selector (`0x08`).
- Interrupt Stack Table (IST) index.
- Gate type and attributes.
- Reserved field.

The current implementation uses interrupt gates with attributes `0x8E`.

Before initializing the IDT, the kernel executes `CLI` to disable maskable hardware interrupts.

The default handler disables interrupts and enters a halt loop. Individual exception handlers and diagnostic reporting have not yet been implemented.

## 5. Compiler Configuration

The kernel is compiled with the `-mgeneral-regs-only` GCC option.

This prevents the compiler from generating floating-point and SIMD instructions that use the x87, MMX and SSE register sets in C code.

This restriction is important at the current development stage because the kernel has not yet implemented the required processor state configuration for using these instruction sets.

## 6. Testing

The implementation was built using the x86-64 cross-compiler and tested by booting the kernel in QEMU.

The kernel successfully initialized the IDT, loaded IDTR and continued execution.

### QEMU verification results

| Parameter | Observed value |
|---|---|
| IDTR Base | `0xFFFFFFFF80003000` |
| IDTR Limit | `0x0000000000000FFF` |
| Number of entries | 256 |
| Total table size | 4096 bytes |

The IDTR limit of `0xFFF` corresponds to a 4096-byte IDT (4096 - 1).

The final kernel message confirms that execution continued after IDT initialization:

`Gaming OS: first boot milestone reached!`

## 7. Current Limitations

- All IDT entries currently point to a common default handler.
- Individual CPU exception handlers are not implemented.
- Exception error codes and CPU register state are not yet reported.
- Hardware interrupt handling and interrupt-controller configuration are not implemented.
- Interrupt Stack Table (IST) configuration is not implemented.
- Maskable interrupts remain disabled at this stage.

## 8. Status

**Status: Implemented, loaded and successfully tested in QEMU.**
EOFcat > docs/technical-notes/idt.md <<'EOF'
# Interrupt Descriptor Table (IDT)

## 1. Overview

The Interrupt Descriptor Table (IDT) is a data structure used by x86-64 processors to determine which handler should be executed when an interrupt or exception occurs.

Each IDT entry describes a handler and contains information such as its address, code segment selector and gate attributes.

In Gaming OS, the IDT provides the initial infrastructure for handling CPU exceptions and hardware interrupts.

## 2. IDT Structure

The current IDT contains 256 entries.

In 64-bit mode, each IDT entry occupies 16 bytes.

| Property | Value |
|---|---|
| Number of entries | 256 |
| Entry size | 16 bytes |
| Total size | 4096 bytes |
| IDTR limit | 4095 (`0xFFF`) |

The current implementation configures all 256 entries to point to a common default handler.

## 3. IDT Registers

The IDTR register stores:

- Base address of the IDT.
- Limit of the IDT (table size minus one).

The `LIDT` instruction loads IDTR with the address and limit of the new table.

The `SIDT` instruction reads the current IDTR value for verification.

## 4. Implementation

The IDT implementation consists of:

- `kernel/include/idt.h` — IDT interface and diagnostic state structure.
- `kernel/arch/x86_64/idt.c` — IDT entry structure, table initialization and IDTR state-reading function.
- `kernel/arch/x86_64/idt_load.S` — Assembly routines for loading IDTR and the default handler.
- `kernel/core/kernel.c` — Calls IDT initialization and prints diagnostic information through the serial port.

Each IDT entry contains:

- Handler address split into offset fields.
- Kernel code segment selector (`0x08`).
- Interrupt Stack Table (IST) index.
- Gate type and attributes.
- Reserved field.

The current implementation uses interrupt gates with attributes `0x8E`.

Before initializing the IDT, the kernel executes `CLI` to disable maskable hardware interrupts.

The default handler disables interrupts and enters a halt loop. Individual exception handlers and diagnostic reporting have not yet been implemented.

## 5. Compiler Configuration

The kernel is compiled with the `-mgeneral-regs-only` GCC option.

This prevents the compiler from generating floating-point and SIMD instructions that use the x87, MMX and SSE register sets in C code.

This restriction is important at the current development stage because the kernel has not yet implemented the required processor state configuration for using these instruction sets.

## 6. Testing

The implementation was built using the x86-64 cross-compiler and tested by booting the kernel in QEMU.

The kernel successfully initialized the IDT, loaded IDTR and continued execution.

### QEMU verification results

| Parameter | Observed value |
|---|---|
| IDTR Base | `0xFFFFFFFF80003000` |
| IDTR Limit | `0x0000000000000FFF` |
| Number of entries | 256 |
| Total table size | 4096 bytes |

The IDTR limit of `0xFFF` corresponds to a 4096-byte IDT (4096 - 1).

The final kernel message confirms that execution continued after IDT initialization:

`Gaming OS: first boot milestone reached!`

## 7. Current Limitations

- All IDT entries currently point to a common default handler.
- Individual CPU exception handlers are not implemented.
- Exception error codes and CPU register state are not yet reported.
- Hardware interrupt handling and interrupt-controller configuration are not implemented.
- Interrupt Stack Table (IST) configuration is not implemented.
- Maskable interrupts remain disabled at this stage.

## 8. Status

**Status: Implemented, loaded and successfully tested in QEMU.**
EOFcat > docs/technical-notes/idt.md <<'EOF'
# Interrupt Descriptor Table (IDT)

## 1. Overview

The Interrupt Descriptor Table (IDT) is a data structure used by x86-64 processors to determine which handler should be executed when an interrupt or exception occurs.

Each IDT entry describes a handler and contains information such as its address, code segment selector and gate attributes.

In Gaming OS, the IDT provides the initial infrastructure for handling CPU exceptions and hardware interrupts.

## 2. IDT Structure

The current IDT contains 256 entries.

In 64-bit mode, each IDT entry occupies 16 bytes.

| Property | Value |
|---|---|
| Number of entries | 256 |
| Entry size | 16 bytes |
| Total size | 4096 bytes |
| IDTR limit | 4095 (`0xFFF`) |

The current implementation configures all 256 entries to point to a common default handler.

## 3. IDT Registers

The IDTR register stores:

- Base address of the IDT.
- Limit of the IDT (table size minus one).

The `LIDT` instruction loads IDTR with the address and limit of the new table.

The `SIDT` instruction reads the current IDTR value for verification.

## 4. Implementation

The IDT implementation consists of:

- `kernel/include/idt.h` — IDT interface and diagnostic state structure.
- `kernel/arch/x86_64/idt.c` — IDT entry structure, table initialization and IDTR state-reading function.
- `kernel/arch/x86_64/idt_load.S` — Assembly routines for loading IDTR and the default handler.
- `kernel/core/kernel.c` — Calls IDT initialization and prints diagnostic information through the serial port.

Each IDT entry contains:

- Handler address split into offset fields.
- Kernel code segment selector (`0x08`).
- Interrupt Stack Table (IST) index.
- Gate type and attributes.
- Reserved field.

The current implementation uses interrupt gates with attributes `0x8E`.

Before initializing the IDT, the kernel executes `CLI` to disable maskable hardware interrupts.

The default handler disables interrupts and enters a halt loop. Individual exception handlers and diagnostic reporting have not yet been implemented.

## 5. Compiler Configuration

The kernel is compiled with the `-mgeneral-regs-only` GCC option.

This prevents the compiler from generating floating-point and SIMD instructions that use the x87, MMX and SSE register sets in C code.

This restriction is important at the current development stage because the kernel has not yet implemented the required processor state configuration for using these instruction sets.

## 6. Testing

The implementation was built using the x86-64 cross-compiler and tested by booting the kernel in QEMU.

The kernel successfully initialized the IDT, loaded IDTR and continued execution.

### QEMU verification results

| Parameter | Observed value |
|---|---|
| IDTR Base | `0xFFFFFFFF80003000` |
| IDTR Limit | `0x0000000000000FFF` |
| Number of entries | 256 |
| Total table size | 4096 bytes |

The IDTR limit of `0xFFF` corresponds to a 4096-byte IDT (4096 - 1).

The final kernel message confirms that execution continued after IDT initialization:

`Gaming OS: first boot milestone reached!`

## 7. Current Limitations

- All IDT entries currently point to a common default handler.
- Individual CPU exception handlers are not implemented.
- Exception error codes and CPU register state are not yet reported.
- Hardware interrupt handling and interrupt-controller configuration are not implemented.
- Interrupt Stack Table (IST) configuration is not implemented.
- Maskable interrupts remain disabled at this stage.

## 8. Status

**Status: Implemented, loaded and successfully tested in QEMU.**
EOFcat > docs/technical-notes/idt.md <<'EOF'
# Interrupt Descriptor Table (IDT)

## 1. Overview

The Interrupt Descriptor Table (IDT) is a data structure used by x86-64 processors to determine which handler should be executed when an interrupt or exception occurs.

Each IDT entry describes a handler and contains information such as its address, code segment selector and gate attributes.

In Gaming OS, the IDT provides the initial infrastructure for handling CPU exceptions and hardware interrupts.

## 2. IDT Structure

The current IDT contains 256 entries.

In 64-bit mode, each IDT entry occupies 16 bytes.

| Property | Value |
|---|---|
| Number of entries | 256 |
| Entry size | 16 bytes |
| Total size | 4096 bytes |
| IDTR limit | 4095 (`0xFFF`) |

The current implementation configures all 256 entries to point to a common default handler.

## 3. IDT Registers

The IDTR register stores:

- Base address of the IDT.
- Limit of the IDT (table size minus one).

The `LIDT` instruction loads IDTR with the address and limit of the new table.

The `SIDT` instruction reads the current IDTR value for verification.

## 4. Implementation

The IDT implementation consists of:

- `kernel/include/idt.h` — IDT interface and diagnostic state structure.
- `kernel/arch/x86_64/idt.c` — IDT entry structure, table initialization and IDTR state-reading function.
- `kernel/arch/x86_64/idt_load.S` — Assembly routines for loading IDTR and the default handler.
- `kernel/core/kernel.c` — Calls IDT initialization and prints diagnostic information through the serial port.

Each IDT entry contains:

- Handler address split into offset fields.
- Kernel code segment selector (`0x08`).
- Interrupt Stack Table (IST) index.
- Gate type and attributes.
- Reserved field.

The current implementation uses interrupt gates with attributes `0x8E`.

Before initializing the IDT, the kernel executes `CLI` to disable maskable hardware interrupts.

The default handler disables interrupts and enters a halt loop. Individual exception handlers and diagnostic reporting have not yet been implemented.

## 5. Compiler Configuration

The kernel is compiled with the `-mgeneral-regs-only` GCC option.

This prevents the compiler from generating floating-point and SIMD instructions that use the x87, MMX and SSE register sets in C code.

This restriction is important at the current development stage because the kernel has not yet implemented the required processor state configuration for using these instruction sets.

## 6. Testing

The implementation was built using the x86-64 cross-compiler and tested by booting the kernel in QEMU.

The kernel successfully initialized the IDT, loaded IDTR and continued execution.

### QEMU verification results

| Parameter | Observed value |
|---|---|
| IDTR Base | `0xFFFFFFFF80003000` |
| IDTR Limit | `0x0000000000000FFF` |
| Number of entries | 256 |
| Total table size | 4096 bytes |

The IDTR limit of `0xFFF` corresponds to a 4096-byte IDT (4096 - 1).

The final kernel message confirms that execution continued after IDT initialization:

`Gaming OS: first boot milestone reached!`

## 7. Current Limitations

- All IDT entries currently point to a common default handler.
- Individual CPU exception handlers are not implemented.
- Exception error codes and CPU register state are not yet reported.
- Hardware interrupt handling and interrupt-controller configuration are not implemented.
- Interrupt Stack Table (IST) configuration is not implemented.
- Maskable interrupts remain disabled at this stage.

## 8. Status

**Status: Implemented, loaded and successfully tested in QEMU.**
EOFcat > docs/technical-notes/idt.md <<'EOF'
# Interrupt Descriptor Table (IDT)

## 1. Overview

The Interrupt Descriptor Table (IDT) is a data structure used by x86-64 processors to determine which handler should be executed when an interrupt or exception occurs.

Each IDT entry describes a handler and contains information such as its address, code segment selector and gate attributes.

In Gaming OS, the IDT provides the initial infrastructure for handling CPU exceptions and hardware interrupts.

## 2. IDT Structure

The current IDT contains 256 entries.

In 64-bit mode, each IDT entry occupies 16 bytes.

| Property | Value |
|---|---|
| Number of entries | 256 |
| Entry size | 16 bytes |
| Total size | 4096 bytes |
| IDTR limit | 4095 (`0xFFF`) |

The current implementation configures all 256 entries to point to a common default handler.

## 3. IDT Registers

The IDTR register stores:

- Base address of the IDT.
- Limit of the IDT (table size minus one).

The `LIDT` instruction loads IDTR with the address and limit of the new table.

The `SIDT` instruction reads the current IDTR value for verification.

## 4. Implementation

The IDT implementation consists of:

- `kernel/include/idt.h` — IDT interface and diagnostic state structure.
- `kernel/arch/x86_64/idt.c` — IDT entry structure, table initialization and IDTR state-reading function.
- `kernel/arch/x86_64/idt_load.S` — Assembly routines for loading IDTR and the default handler.
- `kernel/core/kernel.c` — Calls IDT initialization and prints diagnostic information through the serial port.

Each IDT entry contains:

- Handler address split into offset fields.
- Kernel code segment selector (`0x08`).
- Interrupt Stack Table (IST) index.
- Gate type and attributes.
- Reserved field.

The current implementation uses interrupt gates with attributes `0x8E`.

Before initializing the IDT, the kernel executes `CLI` to disable maskable hardware interrupts.

The default handler disables interrupts and enters a halt loop. Individual exception handlers and diagnostic reporting have not yet been implemented.

## 5. Compiler Configuration

The kernel is compiled with the `-mgeneral-regs-only` GCC option.

This prevents the compiler from generating floating-point and SIMD instructions that use the x87, MMX and SSE register sets in C code.

This restriction is important at the current development stage because the kernel has not yet implemented the required processor state configuration for using these instruction sets.

## 6. Testing

The implementation was built using the x86-64 cross-compiler and tested by booting the kernel in QEMU.

The kernel successfully initialized the IDT, loaded IDTR and continued execution.

### QEMU verification results

| Parameter | Observed value |
|---|---|
| IDTR Base | `0xFFFFFFFF80003000` |
| IDTR Limit | `0x0000000000000FFF` |
| Number of entries | 256 |
| Total table size | 4096 bytes |

The IDTR limit of `0xFFF` corresponds to a 4096-byte IDT (4096 - 1).

The final kernel message confirms that execution continued after IDT initialization:

`Gaming OS: first boot milestone reached!`

## 7. Current Limitations

- All IDT entries currently point to a common default handler.
- Individual CPU exception handlers are not implemented.
- Exception error codes and CPU register state are not yet reported.
- Hardware interrupt handling and interrupt-controller configuration are not implemented.
- Interrupt Stack Table (IST) configuration is not implemented.
- Maskable interrupts remain disabled at this stage.

## 8. Status

**Status: Implemented, loaded and successfully tested in QEMU.**
EOFcat > docs/technical-notes/idt.md <<'EOF'
# Interrupt Descriptor Table (IDT)

## 1. Overview

The Interrupt Descriptor Table (IDT) is a data structure used by x86-64 processors to determine which handler should be executed when an interrupt or exception occurs.

Each IDT entry describes a handler and contains information such as its address, code segment selector and gate attributes.

In Gaming OS, the IDT provides the initial infrastructure for handling CPU exceptions and hardware interrupts.

## 2. IDT Structure

The current IDT contains 256 entries.

In 64-bit mode, each IDT entry occupies 16 bytes.

| Property | Value |
|---|---|
| Number of entries | 256 |
| Entry size | 16 bytes |
| Total size | 4096 bytes |
| IDTR limit | 4095 (`0xFFF`) |

The current implementation configures all 256 entries to point to a common default handler.

## 3. IDT Registers

The IDTR register stores:

- Base address of the IDT.
- Limit of the IDT (table size minus one).

The `LIDT` instruction loads IDTR with the address and limit of the new table.

The `SIDT` instruction reads the current IDTR value for verification.

## 4. Implementation

The IDT implementation consists of:

- `kernel/include/idt.h` — IDT interface and diagnostic state structure.
- `kernel/arch/x86_64/idt.c` — IDT entry structure, table initialization and IDTR state-reading function.
- `kernel/arch/x86_64/idt_load.S` — Assembly routines for loading IDTR and the default handler.
- `kernel/core/kernel.c` — Calls IDT initialization and prints diagnostic information through the serial port.

Each IDT entry contains:

- Handler address split into offset fields.
- Kernel code segment selector (`0x08`).
- Interrupt Stack Table (IST) index.
- Gate type and attributes.
- Reserved field.

The current implementation uses interrupt gates with attributes `0x8E`.

Before initializing the IDT, the kernel executes `CLI` to disable maskable hardware interrupts.

The default handler disables interrupts and enters a halt loop. Individual exception handlers and diagnostic reporting have not yet been implemented.

## 5. Compiler Configuration

The kernel is compiled with the `-mgeneral-regs-only` GCC option.

This prevents the compiler from generating floating-point and SIMD instructions that use the x87, MMX and SSE register sets in C code.

This restriction is important at the current development stage because the kernel has not yet implemented the required processor state configuration for using these instruction sets.

## 6. Testing

The implementation was built using the x86-64 cross-compiler and tested by booting the kernel in QEMU.

The kernel successfully initialized the IDT, loaded IDTR and continued execution.

### QEMU verification results

| Parameter | Observed value |
|---|---|
| IDTR Base | `0xFFFFFFFF80003000` |
| IDTR Limit | `0x0000000000000FFF` |
| Number of entries | 256 |
| Total table size | 4096 bytes |

The IDTR limit of `0xFFF` corresponds to a 4096-byte IDT (4096 - 1).

The final kernel message confirms that execution continued after IDT initialization:

`Gaming OS: first boot milestone reached!`

## 7. Current Limitations

- All IDT entries currently point to a common default handler.
- Individual CPU exception handlers are not implemented.
- Exception error codes and CPU register state are not yet reported.
- Hardware interrupt handling and interrupt-controller configuration are not implemented.
- Interrupt Stack Table (IST) configuration is not implemented.
- Maskable interrupts remain disabled at this stage.

## 8. Status

**Status: Implemented, loaded and successfully tested in QEMU.**
EOFcat > docs/technical-notes/idt.md <<'EOF'
# Interrupt Descriptor Table (IDT)

## 1. Overview

The Interrupt Descriptor Table (IDT) is a data structure used by x86-64 processors to determine which handler should be executed when an interrupt or exception occurs.

Each IDT entry describes a handler and contains information such as its address, code segment selector and gate attributes.

In Gaming OS, the IDT provides the initial infrastructure for handling CPU exceptions and hardware interrupts.

## 2. IDT Structure

The current IDT contains 256 entries.

In 64-bit mode, each IDT entry occupies 16 bytes.

| Property | Value |
|---|---|
| Number of entries | 256 |
| Entry size | 16 bytes |
| Total size | 4096 bytes |
| IDTR limit | 4095 (`0xFFF`) |

The current implementation configures all 256 entries to point to a common default handler.

## 3. IDT Registers

The IDTR register stores:

- Base address of the IDT.
- Limit of the IDT (table size minus one).

The `LIDT` instruction loads IDTR with the address and limit of the new table.

The `SIDT` instruction reads the current IDTR value for verification.

## 4. Implementation

The IDT implementation consists of:

- `kernel/include/idt.h` — IDT interface and diagnostic state structure.
- `kernel/arch/x86_64/idt.c` — IDT entry structure, table initialization and IDTR state-reading function.
- `kernel/arch/x86_64/idt_load.S` — Assembly routines for loading IDTR and the default handler.
- `kernel/core/kernel.c` — Calls IDT initialization and prints diagnostic information through the serial port.

Each IDT entry contains:

- Handler address split into offset fields.
- Kernel code segment selector (`0x08`).
- Interrupt Stack Table (IST) index.
- Gate type and attributes.
- Reserved field.

The current implementation uses interrupt gates with attributes `0x8E`.

Before initializing the IDT, the kernel executes `CLI` to disable maskable hardware interrupts.

The default handler disables interrupts and enters a halt loop. Individual exception handlers and diagnostic reporting have not yet been implemented.

## 5. Compiler Configuration

The kernel is compiled with the `-mgeneral-regs-only` GCC option.

This prevents the compiler from generating floating-point and SIMD instructions that use the x87, MMX and SSE register sets in C code.

This restriction is important at the current development stage because the kernel has not yet implemented the required processor state configuration for using these instruction sets.

## 6. Testing

The implementation was built using the x86-64 cross-compiler and tested by booting the kernel in QEMU.

The kernel successfully initialized the IDT, loaded IDTR and continued execution.

### QEMU verification results

| Parameter | Observed value |
|---|---|
| IDTR Base | `0xFFFFFFFF80003000` |
| IDTR Limit | `0x0000000000000FFF` |
| Number of entries | 256 |
| Total table size | 4096 bytes |

The IDTR limit of `0xFFF` corresponds to a 4096-byte IDT (4096 - 1).

The final kernel message confirms that execution continued after IDT initialization:

`Gaming OS: first boot milestone reached!`

## 7. Current Limitations

- All IDT entries currently point to a common default handler.
- Individual CPU exception handlers are not implemented.
- Exception error codes and CPU register state are not yet reported.
- Hardware interrupt handling and interrupt-controller configuration are not implemented.
- Interrupt Stack Table (IST) configuration is not implemented.
- Maskable interrupts remain disabled at this stage.

## 8. Status

**Status: Implemented, loaded and successfully tested in QEMU.**
EOFcat > docs/technical-notes/idt.md <<'EOF'
# Interrupt Descriptor Table (IDT)

## 1. Overview

The Interrupt Descriptor Table (IDT) is a data structure used by x86-64 processors to determine which handler should be executed when an interrupt or exception occurs.

Each IDT entry describes a handler and contains information such as its address, code segment selector and gate attributes.

In Gaming OS, the IDT provides the initial infrastructure for handling CPU exceptions and hardware interrupts.

## 2. IDT Structure

The current IDT contains 256 entries.

In 64-bit mode, each IDT entry occupies 16 bytes.

| Property | Value |
|---|---|
| Number of entries | 256 |
| Entry size | 16 bytes |
| Total size | 4096 bytes |
| IDTR limit | 4095 (`0xFFF`) |

The current implementation configures all 256 entries to point to a common default handler.

## 3. IDT Registers

The IDTR register stores:

- Base address of the IDT.
- Limit of the IDT (table size minus one).

The `LIDT` instruction loads IDTR with the address and limit of the new table.

The `SIDT` instruction reads the current IDTR value for verification.

## 4. Implementation

The IDT implementation consists of:

- `kernel/include/idt.h` — IDT interface and diagnostic state structure.
- `kernel/arch/x86_64/idt.c` — IDT entry structure, table initialization and IDTR state-reading function.
- `kernel/arch/x86_64/idt_load.S` — Assembly routines for loading IDTR and the default handler.
- `kernel/core/kernel.c` — Calls IDT initialization and prints diagnostic information through the serial port.

Each IDT entry contains:

- Handler address split into offset fields.
- Kernel code segment selector (`0x08`).
- Interrupt Stack Table (IST) index.
- Gate type and attributes.
- Reserved field.

The current implementation uses interrupt gates with attributes `0x8E`.

Before initializing the IDT, the kernel executes `CLI` to disable maskable hardware interrupts.

The default handler disables interrupts and enters a halt loop. Individual exception handlers and diagnostic reporting have not yet been implemented.

## 5. Compiler Configuration

The kernel is compiled with the `-mgeneral-regs-only` GCC option.

This prevents the compiler from generating floating-point and SIMD instructions that use the x87, MMX and SSE register sets in C code.

This restriction is important at the current development stage because the kernel has not yet implemented the required processor state configuration for using these instruction sets.

## 6. Testing

The implementation was built using the x86-64 cross-compiler and tested by booting the kernel in QEMU.

The kernel successfully initialized the IDT, loaded IDTR and continued execution.

### QEMU verification results

| Parameter | Observed value |
|---|---|
| IDTR Base | `0xFFFFFFFF80003000` |
| IDTR Limit | `0x0000000000000FFF` |
| Number of entries | 256 |
| Total table size | 4096 bytes |

The IDTR limit of `0xFFF` corresponds to a 4096-byte IDT (4096 - 1).

The final kernel message confirms that execution continued after IDT initialization:

`Gaming OS: first boot milestone reached!`

## 7. Current Limitations

- All IDT entries currently point to a common default handler.
- Individual CPU exception handlers are not implemented.
- Exception error codes and CPU register state are not yet reported.
- Hardware interrupt handling and interrupt-controller configuration are not implemented.
- Interrupt Stack Table (IST) configuration is not implemented.
- Maskable interrupts remain disabled at this stage.

## 8. Status

**Status: Implemented, loaded and successfully tested in QEMU.**
