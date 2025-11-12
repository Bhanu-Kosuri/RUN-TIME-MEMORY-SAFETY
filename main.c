
/*
Name:Bhanu Kosuri
Project: Run Time Memory Safety
*/

#include "memsafe.h"


//Example 1: Integer pointer safety test
/*
int main(void)
{
    printf("=== INTEGER POINTER CHECK ===\n");

    // Declare memory tracking structure
    Memory Mem;

    // Initialize logging
    MEMSAFE_INIT_LOG;

    // Allocate memory for 5 integers
    int *arr = (int *)MEMSAFE_MALLOC(5 * sizeof(int), &Mem);

    // Test NULL pointer access
    int *ptr = NULL;
    if (MEMSAFE_CHECK(ptr, &Mem, sizeof(int)) == VALID)
    {
        printf("%d\n", *ptr);
    }

    // Test out-of-bounds access
    if (MEMSAFE_CHECK(&arr[5], &Mem, sizeof(int)) == VALID)
    {
        printf("%d\n", arr[5]);
    }

    // Free the memory
    MEMSAFE_FREE(arr, &Mem);

    // Use after free
    if (MEMSAFE_CHECK(&arr[1], &Mem, sizeof(int)) == VALID)
    {
        printf("%d\n", arr[1]);
    }

    // Attempt double free
    MEMSAFE_FREE(arr, &Mem);

    // Final cleanup if needed
    if (!Mem.IS_Freed)
    {
        MEMSAFE_FREE(arr, &Mem);
    }

    MEMSAFE_CLOSE_LOG;
    printf("\n");
    return 0;
}
*/





// Example 2: Character pointer safety test

int main(void)
{
    printf("=== CHARACTER POINTER CHECK ===\n");

    // Declare memory tracking structure
    Memory Mem;

    // Initialize logging
    MEMSAFE_INIT_LOG;

    // Allocate memory for a character buffer
    char *buf = (char *)MEMSAFE_MALLOC(10 * sizeof(char), &Mem);

    // Try to access out of bounds
    if (MEMSAFE_CHECK(&buf[10], &Mem, sizeof(char)) == VALID)
    {
        buf[10] = 'A';
    }

    // Free the memory
    MEMSAFE_FREE(buf, &Mem);

    // Use after free check
    if (MEMSAFE_CHECK(&buf[1], &Mem, sizeof(char)) == VALID)
    {
        buf[1] = 'B';
    }

    // Close the log
    MEMSAFE_CLOSE_LOG;

    printf("\n");
    return 0;
}




