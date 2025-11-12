

#include "memsafe.h"


// Global file pointer
FILE *Log_fptr;



// Initialize memory safety log
void Memsafe_Init_Log(void)
{
    // Try to open log file
    Log_fptr = fopen(LOGS_FILE, "a+");

    if (!Log_fptr)
    {
        printf("%sMEMSAFE ERROR:\tUnable to open %s log file.%s\n",RED, LOGS_FILE, NORMAL);
    }
    else
    {
        printf("%sMEMSAFE INFO:\tLog file initialized successfully.%s\n",GREEN, NORMAL);
    }
}



// Close memory safety log
void Memsafe_Close_Log(void)
{
    if (Log_fptr)
    {
        fclose(Log_fptr);
        Log_fptr = NULL;
    }
}


// Safe malloc wrapper
void *Memsafe_Malloc(size_t Size, Memory *Mem)
{
    void *Ptr = malloc(Size);

    if (Ptr == NULL)
    {
        printf("%sMEMSAFE ERROR:\tFailed to allocate memory!%s\n",RED, NORMAL);
        exit(EXIT_FAILURE);
    }

    // Fill structure details
    Mem->Base = Ptr;
    Mem->Size = Size;
    Mem->IS_Freed = false;

    printf("%sMEMSAFE INFO:\tMemory of %zu bytes allocated successfully.%s\n",GREEN, Size, NORMAL);

    return Ptr;
}


// Safe free wrapper
void Memsafe_Free(void *Ptr, Memory *Mem, int Line_No, char *File)
{
    if (!Mem->IS_Freed)
    {
        free(Ptr);
        Ptr = NULL;
        Mem->IS_Freed = true;

        printf("%sMEMSAFE INFO:\tMemory freed successfully.%s\n",GREEN, NORMAL);
    }
    else
    {
        printf("%sMEMSAFE ERROR:\tDouble free detected!%s\n", RED, NORMAL);

        if (Log_fptr)
        {
            fprintf(Log_fptr,"MEMSAFE: Double free at line %d in file %s\n",Line_No, File);
        }

        exit(EXIT_FAILURE);
    }
}


// Memory safety checker
int Memsafe_Check(void *Ptr, Memory *Mem, size_t Access_Size, int Line_No, char *File)
{
    // Null pointer validation
    if (Ptr == NULL)
    {
        printf("%sMEMSAFE ERROR:\tNULL pointer access!%s\n", RED, NORMAL);

        if (Log_fptr)
        {
            fprintf(Log_fptr,"MEMSAFE: NULL pointer access at line %d in file %s\n", Line_No, File);
        }

        return INVALID;
    }

    // Use-after-free validation
    if (Mem->IS_Freed)
    {
        printf("%sMEMSAFE ERROR:\tUse after free detected!%s\n", RED, NORMAL);

        if (Log_fptr)
        {
            fprintf(Log_fptr,"MEMSAFE: Use after free at line %d in file %s\n", Line_No, File);
        }

        return INVALID;
    }

    // Out-of-bounds validation
    char *start = (char *)Mem->Base;
    char *end = start + Mem->Size;
    char *access_ptr = (char *)Ptr;

    if (access_ptr < start || (access_ptr + Access_Size) > end)
    {
        printf("%sMEMSAFE ERROR:\tOut-of-bounds memory access!%s\n", RED, NORMAL);

        if (Log_fptr)
        {
            fprintf(Log_fptr,"MEMSAFE: Out-of-bounds access at line %d in file %s\n", Line_No, File);
		}

        return INVALID;
    }

    // Everything is safe
    return VALID;

}




