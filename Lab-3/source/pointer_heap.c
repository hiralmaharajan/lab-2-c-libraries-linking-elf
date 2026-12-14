#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *forheap = malloc(sizeof(int));

    if (forheap == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    *forheap = 30;

    printf("=== Pointer and Heap Memory ===\n\n");
    printf("Address of pointer (Stack): %p\n", (void *)&forheap);
    printf("Address of data (Heap):    %p\n", (void *)forheap);
    printf("Value stored:               %d\n", *forheap);

    free(forheap);

    return 0;
}
