# Byte Order Analysis

The experiment used GDB to inspect the bytes of the initialized
global variable.

The inspected value was:

    0x12345678

The observed byte sequence was:

    0x78 0x56 0x34 0x12

This sequence demonstrates little-endian byte ordering.
In little-endian representation, the least significant byte
is stored at the lowest memory address.

The result confirms the byte order used by the tested system.
