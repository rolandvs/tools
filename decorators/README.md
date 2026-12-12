# Decorators in C

C language has no decorators like Python has. Sometimes it is handy to have such functionality and an easy way using macros, a sort of "decorator" in C can be modelled.

## Sample using macros

Lets assume you want to time a function to see if refactoring shows any improvement. Naturally the decorator code, once removed, should not lead to hidden errors, etc. So we use a define `DEBUG` that is set in development and cleared when production code is generated.

```c
#include <stdio.h>
#include <time.h>

#define DEBUG

#ifdef DEBUG
    #define TIMED_CALL(func, a, b) time_decorator(func, a, b, #func)
    
    int time_decorator(int (*func)(int, int), int a, int b, const char *name) {
        clock_t start = clock();
        int result = func(a, b);
        clock_t end = clock();
        printf("%s: %.3f ms\n", name, 
               ((double)(end - start)) / CLOCKS_PER_SEC * 1000.0);
        return result;
    }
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


// Usage
int main() {
    int result = TIMED_CALL(expensive_function, 10, 20);
}
```

```c
// some more precise timing can be achieved using the `clock_gettime` function under Linux
int time_decorator_precise(int (*func)(int, int), int a, int b, const char *func_name) {
    struct timespec start, end;
    
    clock_gettime(CLOCK_MONOTONIC, &start);
    int result = func(a, b);
    clock_gettime(CLOCK_MONOTONIC, &end);
    
    double elapsed = (end.tv_sec - start.tv_sec) * 1000.0;
    elapsed += (end.tv_nsec - start.tv_nsec) / 1000000.0;
    
    printf("%s took %.3f ms\n", func_name, elapsed);
    
    return result;
}
```

## Other useful "decorator" patterns

### Retry decorator

```c
#include <stdio.h>
#include <unistd.h>

int retry_decorator(int (*func)(int, int), int a, int b,
                    const char *func_name, int max_retries) 
{
    int attempt = 0;
    int result;
    
    while (attempt < max_retries) 
    {
        result = func(a, b);
        if (result >= 0) 
        {  // Success condition
            return result;
        }
        attempt++;
        printf("%s failed, retry %d/%d\n", func_name, attempt, max_retries);
        usleep(100000);  // 100ms delay
    }
    printf("%s failed after %d attempts\n", func_name, max_retries);
    return -1;
}
```

### Validation decorator (a.k.a. bounds checking)

```c
int validate_decorator(int (*func)(int, int), int a, int b, int min, int max) 
{
    if (a < min || a > max || b < min || b > max)
    {
        fprintf(stderr, "Error: arguments out of range [%d, %d]\n", min, max);
        return -1;
    }
    return func(a, b);
}
```
