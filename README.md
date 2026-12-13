# Lab 2: C Libraries, Linking, and ELF Executable Structure

## 1. Introduction

This lab explores how C programs use the Standard C Library (libc), how library functions are linked to executable programs, and how Linux executable files are structured using the ELF (Executable and Linkable Format).

The practical experiments demonstrate:

- C header files and library declarations.
- Locations of static and shared C libraries.
- Compilation and preprocessing of C programs.
- Static versus dynamic linking.
- Inspection of ELF headers, program headers, and dynamic sections.

## 2. System Environment

| Component | Details |
|---|---|
| Operating System | Kali Linux |
| Architecture | x86_64 |
| Programming Language | C |
| Compiler | GCC |
| Compiler flags | `-Wall -Wextra -std=c11` |
| Binary inspection tool | GNU readelf |
| Library dependency tool | ldd |
| Version control | Git |

## 3. Practical Program: Process Information

The program displays information about the currently running process.

### Source Code

```c
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>

int main(void)
{
    // Get current process ID
    pid_t my_pid = getpid();
    pid_t my_ppid = getppid();

    // Get current time
    time_t current_time = time(NULL);
    struct tm *time_info = localtime(&current_time);

    // Display process information
    printf("=== Process Information ===\n");

    printf("My Process ID (PID): %d\n", (int)my_pid);
    printf("Parent Process ID: %d\n", (int)my_ppid);

    if (time_info != NULL) {
        printf("Current Time: %s", asctime(time_info));
    }

    printf("Executable Path: /proc/self/exe\n");

    return 0;
}
```

### Compilation

```bash
gcc -Wall -Wextra -std=c11 procinfo.c -o procinfo
```

### Execution

```bash
./procinfo
```

The program successfully displayed the process ID, parent process ID, current time, and the literal /proc/self/exe path. The program prints this path rather than resolving it to the executable's actual filename., parent process ID, current time, and executable path.

![Program execution](screenshots/01-program-output.png)

## 4. C Standard Library: Headers and Compiled Libraries

The C Standard Library provides functions that programmers use in C applications.

It consists of two important parts:

### 4.1 Header Files

Header files contain function declarations, macros, data types, and structure definitions.

The following headers were investigated:

| Header | Purpose |
|---|---|
| `stdio.h` | Standard input/output functions such as printf() |
| `stdlib.h` | General utility functions |
| `sys/types.h` | System data types such as pid_t |
| `unistd.h` | POSIX functions such as getpid() |
| `time.h` | Date and time functions |

Header files were inspected using:

```bash
ls -l /usr/include/stdio.h
ls -l /usr/include/stdlib.h
ls -l /usr/include/sys/types.h
ls -l /usr/include/unistd.h
ls -l /usr/include/time.h
```

Function declarations were searched using grep.

![Header files](screenshots/02-header-files.png)

### 4.2 Preprocessing

The C preprocessor processes directives such as `#include` before compilation.

Command:

```bash
gcc -E procinfo.c -o procinfo.i
```

The generated `procinfo.i` file contains the preprocessed source code, including expanded header contents and macros.

![Preprocessing](screenshots/03-preprocessing.png)

### 4.3 Static and Shared Libraries

The actual compiled library code is provided through library files.

- Static libraries use the `.a` extension.
- Shared libraries commonly use the `.so` extension.

The shared C library was located using:

```bash
ldconfig -p | grep libc.so
```

The static library location was checked using:

```bash
gcc -print-file-name=libc.a
```

Its file size was inspected using:

```bash
ls -lh "$(gcc -print-file-name=libc.a)"
```

The system reported a static library archive of approximately 5.5 MB.

Runtime dependencies were inspected using:

```bash
ldd procinfo
```

The executable depended on `libc.so.6` and the dynamic loader.

![Library locations and dependencies](screenshots/04-library-files-and-dependencies.png)

## 5. Dynamic Linking

Dynamic linking allows an executable to use shared libraries loaded at runtime.

### Compilation

```bash
gcc procinfo.c -o procinfo_dynamic
```

### Execution

```bash
./procinfo_dynamic
```

### Inspection

```bash
file procinfo_dynamic
ldd procinfo_dynamic
```

The executable was identified as a 64-bit ELF PIE executable that was dynamically linked.

Its runtime dependency included:

```text
libc.so.6
```

The dynamic loader was:

```text
/lib64/ld-linux-x86-64.so.2
```

The executable size was approximately 16 KB.

![Dynamic linking](screenshots/05-dynamic-linking.png)

## 6. Static Linking

Static linking incorporates the required library code into the executable during the linking process.

### Compilation

```bash
gcc -static procinfo.c -o procinfo_static
```

### Execution

```bash
./procinfo_static
```

### Inspection

```bash
file procinfo_static
ldd procinfo_static
```

The `file` command identified the executable as statically linked.

The `ldd` command reported:

```text
not a dynamic executable
```

This is expected for this statically linked executable.

### Executable Size Comparison

```bash
ls -lh procinfo_dynamic procinfo_static
```

Observed results:

| Executable | Approximate Size |
|---|---:|
| procinfo_dynamic | 16 KB |
| procinfo_static | 894 KB |

The static executable was significantly larger because the required library code was incorporated during linking.

![Static linking](screenshots/06-static-linking.png)

## 7. ELF Executable Inspection

Linux executables use the ELF (Executable and Linkable Format).

The `readelf` utility was used to inspect the internal structure of the executable.

### 7.1 ELF Header

Command:

```bash
readelf -h procinfo_dynamic
```

Important observations:

| Field | Observed Value |
|---|---|
| Class | ELF64 |
| Data | Little endian |
| OS/ABI | UNIX - System V |
| Type | DYN (PIE executable) |
| Machine | Advanced Micro Devices X86-64 |
| Entry point | 0x10b0 |
| Program headers | 14 |
| Section headers | 31 |

The ELF header contains general information about the executable, including its architecture, entry point, and header table locations.

![ELF Header](screenshots/07-elf-header.png)

### 7.2 ELF Program Headers

Command:

```bash
readelf -l procinfo_dynamic
```

Program headers describe how the operating system loader maps the executable into memory.

Important entries:

| Segment | Purpose |
|---|---|
| LOAD | Describes memory regions to load |
| INTERP | Identifies the dynamic loader |
| DYNAMIC | Contains dynamic linking information |
| GNU_STACK | Describes stack permissions |
| GNU_RELRO | Supports relocation-related memory protection |

The interpreter identified in the experiment was:

```text
/lib64/ld-linux-x86-64.so.2
```

The executable contained four LOAD segments.

![ELF Program Headers](screenshots/08-program-headers.png)

### 7.3 ELF Dynamic Section

Commands:

```bash
readelf -d procinfo_dynamic
readelf -d procinfo_static
```

The dynamic executable contained a NEEDED entry:

```text
Shared library: [libc.so.6]
```

This indicates that the executable requires the C shared library at runtime.

The static executable reported:

```text
There is no dynamic section in this file.
```

This confirms that it does not contain a dynamic section for runtime shared-library dependencies.

![ELF Dynamic Section](screenshots/09-dynamic-section.png)

## 8. Static vs Dynamic Linking Comparison

| Feature | Static Linking | Dynamic Linking |
|---|---|---|
| Library code | Incorporated into executable | Loaded from shared libraries |
| Executable size | Larger | Smaller |
| Runtime shared-library dependency | Not required for linked libc code | Required |
| Library updates | Usually requires relinking | Shared library can be updated independently |
| Memory sharing | Library code is not shared through a common shared-library mapping | Shared library code can be shared between processes |

## 9. Conclusion

This lab demonstrated how C programs interact with the Standard C Library and how library code is linked into executable programs.

The experiments showed that header files provide declarations, while compiled library files provide the actual implementation of library functions.

Both static and dynamic linking were successfully demonstrated. The static executable was approximately 894 KB, whereas the dynamic executable was approximately 16 KB.

Finally, the ELF inspection experiments demonstrated how executable metadata, memory segments, and dynamic linking dependencies can be examined using `readelf`.

Overall, this lab provided practical knowledge of C libraries, compilation, linking, and the internal structure of Linux ELF executables.
