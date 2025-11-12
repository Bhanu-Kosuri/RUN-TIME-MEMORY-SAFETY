

#ifndef MEMSAFE_H
#define MEMSAFE_H


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>


#define VALID						  1
#define INVALID						  0
#define LOGS_FILE					  "MEMSAFE.log"
#define NORMAL          			  "\x1b[0m"
#define RED             			  "\x1b[31m"
#define GREEN           			  "\033[1;32m"
#define MEMSAFE_MALLOC(SIZE, MEM)	  Memsafe_Malloc(SIZE, MEM)
#define MEMSAFE_FREE(PTR, MEM)        Memsafe_Free(PTR, MEM, __LINE__, __FILE__)
#define MEMSAFE_CHECK(PTR, MEM, SIZE) Memsafe_Check(PTR, MEM, SIZE, __LINE__, __FILE__)
#define MEMSAFE_INIT_LOG	  		  Memsafe_Init_Log()
#define MEMSAFE_CLOSE_LOG			  Memsafe_Close_Log()


// Memory Structure
typedef struct
{
	void *Base;
	size_t Size;
	bool IS_Freed;
} Memory;


// Function Prototypes
void Memsafe_Init_Log(void);
void Memsafe_Close_Log(void);
void *Memsafe_Malloc(size_t Size, Memory *Mem);
void Memsafe_Free(void *Ptr, Memory *Mem, int Line_No, char *File);
int Memsafe_Check(void *Ptr, Memory *Mem, size_t Access_Size, int Line_No, char *File);

#endif


