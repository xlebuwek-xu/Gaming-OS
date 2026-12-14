CC = x86_64-elf-gcc
LD = x86_64-elf-ld

BUILD_DIR = build

CFLAGS = -Ikernel/include \
         -mgeneral-regs-only \
         -std=gnu11 \
         -ffreestanding \
         -fno-stack-protector \
         -fno-pic \
         -mno-red-zone \
         -mcmodel=kernel \
         -Wall \
         -Wextra \
         -O2 \
         -Wa,--noexecstack

LDFLAGS = -nostdlib \
          -z max-page-size=0x1000 \
          -T linker.ld

KERNEL_C_SOURCES = kernel/core/exceptions.c \
                   kernel/core/irq.c \
                   kernel/core/pmm.c \
                   kernel/core/timer.c \
                   kernel/drivers/keyboard.c \
                   kernel/drivers/pic.c \
                   kernel/drivers/pit.c \
                   kernel/core/kernel.c \
                   kernel/arch/x86_64/gdt.c \
                   kernel/arch/x86_64/idt.c \
                   kernel/drivers/serial.c

KERNEL_ASM_SOURCES = kernel/arch/x86_64/gdt_load.S \
                     kernel/arch/x86_64/idt_load.S \
                     kernel/arch/x86_64/exceptions.S \
                     kernel/arch/x86_64/irqs.S

KERNEL_OBJECTS = $(BUILD_DIR)/kernel.o \
                 $(BUILD_DIR)/irq.o \
                 $(BUILD_DIR)/irqs.o \
                 $(BUILD_DIR)/pic.o \
                 $(BUILD_DIR)/pit.o \
                 $(BUILD_DIR)/timer.o \
                 $(BUILD_DIR)/pmm.o \
                 $(BUILD_DIR)/keyboard.o \
                 $(BUILD_DIR)/gdt.o \
                 $(BUILD_DIR)/gdt_load.o \
                 $(BUILD_DIR)/idt.o \
                 $(BUILD_DIR)/idt_load.o \
                 $(BUILD_DIR)/exceptions.o \
                 $(BUILD_DIR)/serial.o \
                 $(BUILD_DIR)/exception_dispatcher.o

KERNEL = $(BUILD_DIR)/kernel.elf

.PHONY: all clean

all: $(KERNEL)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/kernel.o: kernel/core/kernel.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/irq.o: kernel/core/irq.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/irqs.o: kernel/arch/x86_64/irqs.S | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/timer.o: kernel/core/timer.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/pmm.o: kernel/core/pmm.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/keyboard.o: kernel/drivers/keyboard.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/gdt.o: kernel/arch/x86_64/gdt.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/gdt_load.o: kernel/arch/x86_64/gdt_load.S | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/idt.o: kernel/arch/x86_64/idt.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/serial.o: kernel/drivers/serial.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/pic.o: kernel/drivers/pic.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/pit.o: kernel/drivers/pit.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/idt_load.o: kernel/arch/x86_64/idt_load.S | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/exceptions.o: kernel/arch/x86_64/exceptions.S | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/exception_dispatcher.o: kernel/core/exceptions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(KERNEL_OBJECTS) linker.ld
	$(LD) $(LDFLAGS) $(KERNEL_OBJECTS) -o $@

clean:
	rm -rf $(BUILD_DIR)
