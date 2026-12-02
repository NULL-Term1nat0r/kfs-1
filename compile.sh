#!/bin/bash
set -e

# 1. Assembly und C als 32-Bit kompilieren
nasm -f elf32 boot.s -o boot.o
gcc -m32 -fno-pie -fno-pic -ffreestanding -fno-rtti -fno-builtin -fno-exceptions -fno-stack-protector -nostdlib -nodefaultlibs -c kernel.c -o kernel.o

# 2. Mit deinem Linker-Skript zu einer 32-Bit ELF-Binary verbinden
ld -m elf_i386 -T linker.ld boot.o kernel.o -o kernel.bin

# 3. Prüfen, ob GRUB den Multiboot-Header erkennt
grub-file --is-x86-multiboot kernel.bin && echo "Multiboot OK!"

# 4. ISO-Struktur anlegen und mit GRUB (nur i386-pc, ohne EFI/mformat) verpacken
mkdir -p isodir/boot/grub
cp kernel.bin isodir/boot/kernel.bin
cat << 'EOF' > isodir/boot/grub/grub.cfg
set timeout=0
set timeout_style=hidden
set default=0

menuentry "KFS_1" {
    multiboot /boot/kernel.bin
    boot
}
EOF

grub-mkrescue -d /usr/lib/grub/i386-pc -o kernel.iso isodir
qemu-system-i386 -cdrom kernel.iso
