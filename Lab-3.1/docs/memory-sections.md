# ELF Memory Sections

## Text Section
The .text section contains the executable machine instructions
of the program.

## Read-Only Data Section
The .rodata section stores constant data, including string literals.

## Initialized Data Section
The .data section stores global and static variables that have
an initial value.

## Uninitialized Data Section
The .bss section stores global and static variables that are
uninitialized or initialized to zero.

## GDB Verification
The `info files` command displays section address ranges.
These ranges help identify where program sections are located
in virtual memory.
