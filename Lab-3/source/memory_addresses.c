#include <stdio.h>
#include <stdlib.h>

int global_var = 100;
int uninitialized_global;

int main(void)
{
    int local_var = 10;
    static int static_var = 50;
    int *heap_var = malloc(sizeof(int));

    if (heap_var == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    *heap_var = 200;

    printf("=== Memory Addresses ===\n");
    printf("Global variable:       %p\n", (void *)&global_var);
    printf("Uninitialized global:  %p\n", (void *)&uninitialized_global);
    printf("Static variable:       %p\n", (void *)&static_var);
    printf("Local variable:        %p\n", (void *)&local_var);
    printf("Heap variable:         %p\n", (void *)heap_var);

    free(heap_var);
    return 0;
}
