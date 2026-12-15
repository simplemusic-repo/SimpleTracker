#!/bin/sh
# Baut SimpleTracker (Amiga-Programm) - braucht gcc-m68k-linux-gnu und python3
set -e
cd "$(dirname "$0")"
cat > start.s <<'S'
	.section .text.a,"ax"
	.globl _start
_start:	movem.l %d2-%d7/%a2-%a6,-(%sp)
	jsr amain
	movem.l (%sp)+,%d2-%d7/%a2-%a6
	rts
S
m68k-linux-gnu-gcc -m68020 -O2 -fomit-frame-pointer -ffreestanding -finput-charset=UTF-8 -fexec-charset=ISO-8859-1 -fno-builtin -fno-tree-loop-distribute-patterns -fno-pic -fno-stack-protector -fno-jump-tables -fno-asynchronous-unwind-tables -fno-strict-aliasing -Wall -Wno-unused -Wno-parentheses -Wno-misleading-indentation -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast $DEFS -c main.c -o main.o
m68k-linux-gnu-as -m68020 start.s -o start.o
cat > l.ld <<'S'
SECTIONS { .text : { *(.text.a) *(.text .text.*) *(.rodata .rodata.*) } .data : { *(.data .data.*) } .bss : { *(.bss .bss.*) *(COMMON) } /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) } }
S
m68k-linux-gnu-ld -r -T l.ld start.o main.o -o all.o
python3 hunk.py all.o ${OUT:-SimpleTracker}
