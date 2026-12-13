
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
