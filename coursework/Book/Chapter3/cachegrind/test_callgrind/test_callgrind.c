/*
Build it:
    
    gcc -O2 -g -o test_callgrind test_callgrind.c

Run under Callgrind:

    valgrind --tool=callgrind --dump-instr=yes ./test_callgrind

 A file callgrind.out.<pid> will be created in the current directory.
Check it with:
    callgrind_annotate callgrind.out.* | head -n 30

Open in KCachegrind with:
    ./run_kcachegrind.sh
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
