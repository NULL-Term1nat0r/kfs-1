SRC_DIR   := src
INC_DIR   := include
BUILD_DIR := build

# Automatically find all .s and .c files in src/ and all subfolders
ASM_SRCS := $(shell find $(SRC_DIR) -type f -name '*.s')
C_SRCS   := $(shell find $(SRC_DIR) -type f -name '*.c')

# Mirror the src/ folder structure inside build/ (e.g. src/cpu/idt.c -> build/cpu/idt.o)
ASM_OBJS := $(patsubst $(SRC_DIR)/%.s, $(BUILD_DIR)/%.o, $(ASM_SRCS))
C_OBJS   := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(C_SRCS))
OBJS     := $(ASM_OBJS) $(C_OBJS)
DEPS     := $(OBJS:.o=.d)

# Output files
KERNEL_BIN := $(BUILD_DIR)/kernel.bin
ISO_IMAGE  := kernel.iso
ISO_DIR    := $(BUILD_DIR)/isodir
GRUB_CFG   := $(ISO_DIR)/boot/grub/grub.cfg
LINKER     := linker.ld

# Tools & Flags
AS      := nasm
ASFLAGS := -f elf32

CC      := gcc
CFLAGS  := -m32 -ffreestanding -fno-pie -fno-pic -fno-builtin \
           -fno-stack-protector -nostdlib -nodefaultlibs \
           -I$(INC_DIR) -MMD -MP -Wall -Wextra

LD      := ld
LDFLAGS := -m elf_i386 -T $(LINKER)

QEMU      := qemu-system-i386
QEMUFLAGS := -cdrom $(ISO_IMAGE) -d int,cpu_reset -no-reboot

.PHONY: all check iso run clean

all: $(ISO_IMAGE)

# Compile Assembly from any subfolder inside src/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

# Compile C from any subfolder inside src/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Link kernel binary
$(KERNEL_BIN): $(OBJS) $(LINKER)
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) $(OBJS) -o $@

# Verify Multiboot header
check: $(KERNEL_BIN)
	@grub-file --is-x86-multiboot $(KERNEL_BIN) && echo "Multiboot OK!"

# Generate GRUB config and build bootable ISO
$(GRUB_CFG):
	@mkdir -p $(dir $@)
	@printf 'set timeout=0\nset timeout_style=hidden\nset default=0\n\nmenuentry "KFS_1" {\n    multiboot /boot/kernel.bin\n    boot\n}\n' > $@

$(ISO_IMAGE): check $(GRUB_CFG)
	cp $(KERNEL_BIN) $(ISO_DIR)/boot/kernel.bin
	grub-mkrescue -d /usr/lib/grub/i386-pc -o $@ $(ISO_DIR)

iso: $(ISO_IMAGE)

run: $(ISO_IMAGE)
	$(QEMU) $(QEMUFLAGS)

clean:
	rm -rf $(BUILD_DIR) $(ISO_IMAGE)

# Include auto-generated header dependency files (.d)
-include $(DEPS)