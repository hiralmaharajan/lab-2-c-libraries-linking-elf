# Lab 2.1: C Libraries, Linking, and ELF Executable Structure

## 1. Introduction

This practical lab explores how C programs use system libraries, how GCC processes source code, and how Linux handles statically and dynamically linked executables.

The experiment uses a C program named `procinfo.c` to display process information, including the process ID (PID), parent process ID (PPID), and current system time.

The lab also investigates ELF (Executable and Linkable Format), the standard executable file format used by Linux.

## 2. Objectives

The main objectives are:

- Understand how C programs use standard library functions.
- Identify the locations of C header files and compiled libraries.
- Understand the preprocessing stage of compilation.
- Compare static and dynamic linking.
- Examine executable sizes and shared library dependencies.
- Inspect ELF headers, program headers, and dynamic sections.

## 3. System Environment

| Component | Details |
|---|---|
| Operating System | Kali Linux |
| Architecture | x86_64 |
| Compiler | GCC |
| Programming Language | C |
| Executable Format | ELF64 |
| Tools | GCC, readelf, ldd, file, grep |

## 4. Source Code

The experiment uses `procinfo.c`.

The program performs the following operations:

- `getpid()` obtains the current process ID.
- `getppid()` obtains the parent process ID.
- `time()` obtains the current system time.
- `localtime()` converts the time into local time information.
- `printf()` displays the results.
- `asctime()` formats the local time as readable text.

The program also prints `/proc/self/exe` as a literal string. It does not resolve or retrieve the actual executable path.

### Source Code

```c
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>

int main(void)
{
    // Get the current process ID
    pid_t my_pid = getpid();

    // Get the parent process ID
    pid_t my_ppid = getppid();

    // Get the current date and time
    time_t current_time = time(NULL);
    struct tm *time_info = localtime(&current_time);

    // Display process information
    printf("=== Process Information ===\n");
    printf("My Process ID (PID): %d\n", (int)my_pid);
    printf("Parent Process ID: %d\n", (int)my_ppid);

    // Display the current time
    if (time_info != NULL)
    {
        printf("Current Time: %s", asctime(time_info));
    }
    else
    {
        printf("Current Time: Unable to retrieve time\n");
    }

    // Display the executable path label
    printf("Executable Path: /proc/self/exe\n");

    return 0;
}
```

### Compilation and Execution

Run these commands from the repository root (`~/os`):

```bash
gcc -Wall -Wextra -std=c11 Lab-2.1/source/procinfo.c -o Lab-2.1/source/procinfo
./Lab-2.1/source/procinfo
```

The program compiled and executed successfully.

![Program Output](screenshots/01-program-output.png)

## 5. C Header Files

Header files provide declarations of functions, types, and other definitions needed by C programs.

The experiment investigated standard header files, including:

- `stdio.h`
- `stdlib.h`
- `unistd.h`
- `time.h`
- `sys/types.h`

The standard headers are available under `/usr/include/` and architecture-specific directories.

On this system, the `sys/types.h` header was found at:

`/usr/include/x86_64-linux-gnu/sys/types.h`

The experiment also used `grep` to locate declarations such as `printf()` and `getpid()`.

![Header Files](screenshots/02-header-files.png)

## 6. Preprocessing

Preprocessing is the first major stage of C compilation.

The C preprocessor handles directives such as `#include` and expands macros before the compiler translates the source code.

Run the following command from the repository root to generate the preprocessed source:

```bash
gcc -E Lab-2.1/source/procinfo.c -o Lab-2.1/source/procinfo.i
```

The resulting `procinfo.i` file contains the expanded source and included header content.

The generated file was approximately 78 KB.

![Preprocessing](screenshots/03-preprocessing.png)

## 7. C Library Locations

The experiment investigated the locations of the GNU C Library (glibc) files.

The following files were identified:

| Library | Location |
|---|---|
| Shared C library | `/usr/lib/x86_64-linux-gnu/libc.so.6` |
| Static C library | `/usr/lib/x86_64-linux-gnu/libc.a` |
| Linker script | `/usr/lib/x86_64-linux-gnu/libc.so` |

The observed sizes were:

- `libc.so.6`: approximately 2.0 MB.
- `libc.a`: approximately 5.5 MB.

The GCC command `gcc -print-file-name=libc.a` was also used to identify the static library archive selected through GCC's library search paths.

![Library Locations](screenshots/04-library-locations.png)

## 8. Dynamic Linking

Dynamic linking uses shared libraries that are loaded when the executable runs.

The dynamic executable was created using:

```bash
gcc -Wall -Wextra -std=c11 Lab-2.1/source/procinfo.c -o Lab-2.1/source/procinfo_dynamic
```

The `file` command identified the executable as a 64-bit ELF PIE executable with dynamic linking.

The executable uses the shared C library at runtime.

![Dynamic Linking](screenshots/05-dynamic-linking.png)

## 9. Static Linking

Static linking includes the required library code in the executable during compilation.

The static executable was created using:

```bash
gcc -Wall -Wextra -std=c11 -static Lab-2.1/source/procinfo.c -o Lab-2.1/source/procinfo_static
```

The `file` command confirmed that the executable was statically linked.

Unlike the dynamic executable, it does not require the shared C library to be loaded dynamically at runtime.

![Static Linking](screenshots/06-static-linking.png)

### Static Program Execution

The static executable was also executed successfully:

```bash
./Lab-2.1/source/procinfo_static
```

It displayed the process information and current time.

![Static Program Output](screenshots/07-static-program-output.png)

## 10. Executable Size Comparison

The `ls -lh` and `file` commands were used to compare both executable files.

| Executable | Observed Size | Linking Type |
|---|---:|---|
| `procinfo_dynamic` | 16 KB | Dynamic |
| `procinfo_static` | 894 KB | Static |

The static executable is considerably larger because it contains the required library code.

The dynamic executable is smaller because it uses shared libraries instead of including all required library code in the executable.

![Executable Size Comparison](screenshots/08-executable-size-comparison.png)

## 11. Shared Library Dependencies

The `ldd` command was used to inspect the dynamic dependencies of both executables.

Command:

```bash
ldd Lab-2.1/source/procinfo_dynamic
```

The dynamic executable showed these dependencies:

- `linux-vdso.so.1`
- `libc.so.6`
- `/lib64/ld-linux-x86-64.so.2`

The static executable was checked using:

```bash
ldd Lab-2.1/source/procinfo_static
```

The output was:

`not a dynamic executable`

This confirms that the static executable does not use dynamic shared-library dependencies.

![LDD Dependencies](screenshots/09-ldd-dependencies.png)

## 12. ELF Header Inspection

ELF stands for Executable and Linkable Format. It describes the structure and properties of executable files.

The following command was used:

```bash
readelf -h Lab-2.1/source/procinfo_dynamic
```

Important observed results:

| ELF Field | Observed Value |
|---|---|
| Class | ELF64 |
| Data | Little endian |
| OS/ABI | UNIX - System V |
| Type | DYN (Position-Independent Executable) |
| Machine | Advanced Micro Devices X86-64 |
| Entry Point | 0x10b0 |
| Program Headers | 14 |
| Section Headers | 31 |

These results confirm that the executable is a 64-bit ELF file designed for the x86-64 architecture.

![ELF Header](screenshots/10-elf-header.png)

## 13. ELF Program Headers

The following command was used to inspect the program headers:

```bash
readelf -l Lab-2.1/source/procinfo_dynamic
```

The executable contains 14 program headers.

Important entries include:

- `PHDR`: Describes the program header table.
- `INTERP`: Identifies the dynamic linker.
- `LOAD`: Describes segments loaded into memory.
- `DYNAMIC`: Contains dynamic-linking information.
- `NOTE`: Contains additional metadata.
- `GNU_STACK`: Describes stack permissions.
- `GNU_RELRO`: Provides protection for relocation-related memory.

The dynamic linker identified in the output was:

`/lib64/ld-linux-x86-64.so.2`

The four `LOAD` segments have different memory permissions, including read-only, read-execute, and read-write.

![Program Headers](screenshots/11-program-headers.png)

## 14. ELF Dynamic Section

The dynamic section was examined using:

```bash
readelf -d Lab-2.1/source/procinfo_dynamic
```

The dynamic executable contained 26 entries.

The most important entry was:

`NEEDED Shared library: [libc.so.6]`

This indicates that the executable requires the GNU C Library at runtime.

The static executable was inspected using:

```bash
readelf -d Lab-2.1/source/procinfo_static
```

The result was:

`There is no dynamic section in this file.`

This demonstrates the difference between the dynamic and static executable structures.

![Dynamic Section Comparison](screenshots/12-dynamic-section-comparison.png)

## 15. Static and Dynamic Linking Comparison

| Feature | Dynamic Linking | Static Linking |
|---|---|---|
| Library code | Uses shared libraries | Includes required library code |
| Executable size | Smaller | Larger |
| Runtime dependencies | Requires shared libraries | No dynamic shared-library dependencies |
| Library updates | Can benefit from shared-library updates | Contains its linked library code |
| Example size | 16 KB | 894 KB |

Both methods have advantages depending on the application's requirements.

Dynamic linking reduces executable size and allows shared libraries to be reused. Static linking produces a larger executable but avoids runtime dependencies on the linked shared libraries.

## 16. Results and Discussion

The practical experiments were completed successfully.

The C program compiled and executed correctly using GCC. The header files and library locations were investigated, and the preprocessing stage generated the expected output file.

Both dynamic and static executables were created and executed successfully.

The executable size comparison showed that the static executable was significantly larger than the dynamic executable.

The `ldd` and `readelf` commands confirmed the differences in library dependencies and ELF structures.

The ELF header, program headers, and dynamic section provided a better understanding of how Linux executable files are organized and loaded.

## 17. Conclusion

This practical lab provided a better understanding of C libraries, compilation, linking, and ELF executable structure in Linux.

Through practical experiments, I learned how header files are included, how preprocessing works, and where shared and static libraries are located.

I also compared static and dynamic linking by compiling and executing two versions of the same C program.

Finally, I used ELF inspection tools to examine executable headers, program segments, and dynamic dependencies.

Overall, this lab improved my practical knowledge of GCC, Linux libraries, linking methods, and executable file structures.

---

**Repository:** [Lab 2 – C Libraries, Linking, and ELF Executable Structure](https://github.com/hiralmaharajan/lab-2-c-libraries-linking-elf)

**Lab Folder:** `Lab-2.1/`

**Note:** Executable binaries and generated preprocessing files are retained locally for practical verification and are excluded from Git tracking.
