/**
 *
 * A way to use a "decorator" in C language.
 *
 * Lets assume you want to time a function to see if refactoring 
 * shows any improvement. Naturally the code, once removed should
 * not lead to hidden errors, etc. So we use a define `DEBUG` that
 * is set in development and cleared when production code is generated.
 *
 * In some situations, like under Linux, a more precise timing can be used.
 */

#include <stdio.h>
#include <time.h>

#define DEBUG 1
#define PRECISE 1

#ifdef DEBUG
    #define TIMED_CALL(func, a, b) time_decorator(func, a, b, #func)

    #ifndef PRECISE
    int time_decorator(int (*func)(int, int), int a, int b, const char *name) {
        clock_t start = clock();
        int result = func(a, b);
        clock_t end = clock();
        printf("%s: %.3f ms\n", name, ((double)(end - start)) / CLOCKS_PER_SEC * 1000.0);
        return result;
    }
    #else
    // time_decorator_precise
    int time_decorator(int (*func)(int, int), int a, int b, const char *func_name) {
        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);
        int result = func(a, b);
        clock_gettime(CLOCK_MONOTONIC, &end);
        double elapsed = (end.tv_sec - start.tv_sec) * 1000.0;
        elapsed += (end.tv_nsec - start.tv_nsec) / 1000000.0;
        printf("%s took %.3f ms\n", func_name, elapsed);
        return result;
    }
    #endif
    //
    #else
    #define TIMED_CALL(func, a, b) func(a, b)
#endif


int expensive_function(int a, int b) {
    int result = 0;
    for (int i = 0; i < 1000000; i++) {
        result += a * b;
    }
    return result;
}


int main() {
    int result = TIMED_CALL(expensive_function, 10, 20);
}
