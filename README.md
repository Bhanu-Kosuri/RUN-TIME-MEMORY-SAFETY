RUN TIME MEMORY SAFETY PROJECT:
The Run-Time Memory Safety project is a C implementation designed to detect and prevent common memory-related issues during program execution. 
It ensures safer dynamic memory management by identifying and reporting invalid memory operations in real time.
This system detects and handles:
1.Null pointer access
2.Dangling pointer access (use-after-free)
3.Out-of-bounds access
4.Double free errors
5.Memory leaks
By integrating these checks, the project enhances program reliability and helps developers debug memory misuse effectively during runtime.

Compile the program: gcc *.c or gcc *.c -o RunTime

Run the program: ./a.out or ./RunTime

