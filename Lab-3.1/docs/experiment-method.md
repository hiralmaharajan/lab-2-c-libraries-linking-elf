# Experiment Method

## Objective
The experiment examines how a compiled C program uses the ELF text,
read-only data, initialized data, and uninitialized data sections.

## Compilation
The program was compiled with debugging information:

    gcc -g -Wall -Wextra -std=c11 source/demo2.c -o source/demo2

## Execution
The compiled program was executed to verify its output and display
the addresses of the global variable, string, and function.

## GDB Inspection
GDB was used to:
- Set a breakpoint in the program.
- Inspect executable section information with `info files`.
- Examine variable addresses and stored values.
- Display string contents.
- Disassemble program functions.
- Inspect individual bytes in memory.

## Result
The program executed successfully, and GDB provided information
about the program's memory layout and machine instructions.
