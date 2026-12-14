#include <stdio.h>
#include <stdlib.h>

int global_var = 150;
int bss_var;

int main(void)
{
    int local_var = 30;
    static int local_static = 20;

    int *heap_var = malloc(sizeof(int));

    if (heap_var == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    *heap_var = 500;

    printf("=== Memory Address Exploration ===\n\n");

    printf("Global variable (Data): %p\n", (void *)&global_var);
    printf("BSS variable:            %p\n", (void *)&bss_var);
    printf("Local variable (Stack):  %p\n", (void *)&local_var);
    printf("Static variable (Data):  %p\n", (void *)&local_static);
    printf("Pointer (Stack):         %p\n", (void *)&heap_var);
    printf("Allocated data (Heap):   %p\n", (void *)heap_var);

    printf("\nValue stored in heap: %d\n", *heap_var);

    free(heap_var);

    return 0;
}
