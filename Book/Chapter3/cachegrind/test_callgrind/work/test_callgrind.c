/*
Build it:
    
    gcc -O2 -g -o test_callgrind test_callgrind.c

Run under Callgrind:

    valgrind --tool=callgrind ./test_callgrind

*/

#include <stdio.h>

long fib(int n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

int main(void) {
    long sum = 0;
    for (int i = 0; i < 30; i++) {
        sum += fib(20);  // a bit of work for Callgrind to see
    }
    printf("Sum = %ld\n", sum);
    return 0;
}
