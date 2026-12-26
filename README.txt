NOVA OS - initial source tree

This folder is a safe starting scaffold for a from-scratch x86_64 OS project.

Important:
- This is not a Linux distribution and does not use Debian as its base.
- The current Windows GCC is not a cross-compiler for a freestanding OS.
- The source file is not bootable yet.
- No disk partitions, Windows system files, or existing user files are changed.

Folders:
boot/    bootloader integration (to be added)
kernel/  kernel source
drivers/ hardware drivers
lib/     kernel support libraries
tools/   build utilities
build/   generated build files
docs/    design notes
