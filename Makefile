
# SingularityOS build system

CC      := gcc
LD      := ld
ASM     := nasm
XORRISO := xorriso
LIMINE  := third_party/limine/limine
QEMU    := qemu-system-x86_64

BUILD    := build
ISO_ROOT := $(BUILD)/iso_root
KERNEL   := $(BUILD)/kernel.elf
ISO      := $(BUILD)/SingularityOS.iso

ASMFLAGS := -f elf64

# Freestanding x86-64 kernel compilation flags
CFLAGS := -std=gnu11 \
          -ffreestanding \
          -fno-stack-protector \
          -fno-pie \
          -mno-red-zone \
          -mcmodel=kernel \
          -m64 \
          -Wall -Wextra \
          -g -O2 \
          -I./ -Isrc

# Find all C and NASM source files
SOURCES     := $(shell find kernel boot -name '*.c')
ASM_SOURCES := $(shell find kernel boot -name '*.asm')

OBJECTS     := $(patsubst %.c,$(BUILD)/%.o,$(SOURCES))
ASM_OBJECTS := $(patsubst %.asm,$(BUILD)/%.o,$(ASM_SOURCES))

DEPS := $(OBJECTS:.o=.d)

.PHONY: all run clean rebuild

all: $(ISO)

# Compile C source files
$(BUILD)/%.o: %.c | $(BUILD)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Assemble NASM source files
$(BUILD)/%.o: %.asm | $(BUILD)
	mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS) $< -o $@

# Link all C and assembly object files
$(KERNEL): $(OBJECTS) $(ASM_OBJECTS) linker.ld | $(BUILD)
	$(LD) -nostdlib -static \
	    -z max-page-size=0x1000 \
	    -T linker.ld \
	    -o $@ $(OBJECTS) $(ASM_OBJECTS)

# Create build directory
$(BUILD):
	mkdir -p $(BUILD)

# Package the kernel and Limine into a bootable BIOS ISO
$(ISO): $(KERNEL) boot/limine.conf boot/Lat2-Terminus16.psfu \
        third_party/limine/limine-bios.sys \
        third_party/limine/limine-bios-cd.bin \
        $(LIMINE)
	rm -rf $(ISO_ROOT)
	mkdir -p $(ISO_ROOT)/boot/limine

	cp $(KERNEL) $(ISO_ROOT)/boot/kernel.elf
	cp boot/Lat2-Terminus16.psfu $(ISO_ROOT)/boot/Lat2-Terminus16.psfu
	cp boot/limine.conf $(ISO_ROOT)/boot/limine/limine.conf
	cp third_party/limine/limine-bios.sys \
	   third_party/limine/limine-bios-cd.bin \
	   $(ISO_ROOT)/boot/limine/

	$(XORRISO) -as mkisofs \
	    -R -r -J \
	    -b boot/limine/limine-bios-cd.bin \
	    -no-emul-boot -boot-load-size 4 -boot-info-table \
	    $(ISO_ROOT) \
	    -o $(ISO)

	$(LIMINE) bios-install $(ISO)

# Build and launch SingularityOS in QEMU
run: $(ISO)
	$(QEMU) -M q35 -m 256M \
	    -cdrom $(ISO) -boot d \
	    -serial stdio

# Force a complete rebuild
rebuild:
	$(MAKE) clean
	$(MAKE) all

# Remove generated build artifacts
clean:
	rm -rf $(BUILD)

# Automatically track C header dependencies
-include $(DEPS)
