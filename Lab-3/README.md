# Lab 3: Data Types and OS Memory Management

## 1. Introduction

This laboratory explores how C data types use memory and how the operating system manages process memory. It focuses on data type sizes, memory addresses, pointers, stack memory, and heap allocation.

## 2. Objectives

- Examine the sizes of different C data types.
- Understand global, static, and local variables.
- Identify stack and heap memory addresses.
- Understand pointers and dynamic memory allocation.
- Practice compiling and executing C programs using GCC.

## 3. System Environment

| Component | Details |
|---|---|
| Operating System | Kali Linux |
| Architecture | 64-bit |
| Programming Language | C |
| Compiler | GCC |
| Compiler Standard | C11 |

## 4. Experiment 1: Data Type Size Exploration

The first program uses the sizeof() operator to display the memory occupied by different C data types.

### Source File

`source/datatypes.c`

### Compilation

```bash
gcc -Wall -Wextra -std=c11 source/datatypes.c -o source/datatypes
```

### Execution

```bash
./source/datatypes
```

### Result

The program displays the sizes of char, int, float, double, long, unsigned int, and long long.

On this 64-bit system, the observed sizes are:

| Data Type | Size |
|---|---:|
| char | 1 byte |
| int | 4 bytes |
| float | 4 bytes |
| double | 8 bytes |
| long | 8 bytes |
| unsigned int | 4 bytes |
| long long | 8 bytes |

### Explanation

The size of long can differ between 32-bit and 64-bit systems because the operating system's data model and compiler implementation determine its size. On this 64-bit Linux system, long occupies 8 bytes, while on many 32-bit systems it occupies 4 bytes.

### Screenshot

![Data Type Sizes](screenshots/01-datatype-sizes.png)

## 5. Experiment 2: Observing Memory Addresses

The second program demonstrates how different variables occupy memory locations.

It uses global, uninitialized global, static, local, and dynamically allocated variables.

### Source File

`source/memory_addresses.c`

### Compilation

```bash
gcc -Wall -Wextra -std=c11 source/memory_addresses.c -o source/memory_addresses
```

### Execution

```bash
./source/memory_addresses
```

### Result and Observation

The program displays the memory addresses of different variables.

- Global variables are stored in the data or BSS segment.
- Static variables are stored in the data segment.
- Local variables are generally stored on the stack.
- Dynamically allocated memory is stored on the heap.

The addresses demonstrate that a process uses different memory regions for different purposes.

### Screenshot

![Memory Addresses](screenshots/02-memory-addresses.png)

## 6. Experiment 3: Pointer and Heap Memory Allocation

The third program demonstrates pointer usage and dynamic memory allocation with malloc().

### Source File

`source/pointer_heap.c`

### Compilation

```bash
gcc -Wall -Wextra -std=c11 source/pointer_heap.c -o source/pointer_heap
```

### Execution

```bash
./source/pointer_heap
```

### Result and Observation

The program creates a pointer variable and allocates memory dynamically on the heap.

It displays:
- The address of the pointer variable on the stack.
- The address of the allocated memory on the heap.
- The value stored in the allocated memory.

The free() function releases the allocated memory after use.

### Screenshot

![Pointer and Heap](screenshots/03-pointer-heap.png)

## 7. Compilation and Testing

All three C programs were compiled using GCC with the -Wall, -Wextra, and -std=c11 options.

The programs executed successfully without compilation errors.

### Compilation Screenshot

![Compilation](screenshots/04-compilation.png)

## 8. Results and Discussion

The experiments demonstrate the relationship between C programming and operating system memory management.

The sizeof() operator identifies the memory requirements of different data types. Memory address observations demonstrate the separation of global, static, stack, and heap memory. Pointer operations show how programs access dynamically allocated memory.

These experiments provide practical knowledge of how a C program uses memory during execution.

## 9. Conclusion

This laboratory provided practical experience with C data types, process memory organization, pointers, and dynamic memory allocation.

The experiments showed that different data types require different amounts of memory and that variables are stored in different memory regions depending on their declaration and allocation method.

The use of GCC and Linux terminal commands helped demonstrate how C programs interact with the operating system's memory management system.
