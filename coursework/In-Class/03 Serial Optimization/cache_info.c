/*
 * How to run:
    gcc -o cache_info cache_info.c
    ./cache_info
 */


#ifdef __APPLE__
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/sysctl.h>
#include <assert.h>

int main(void) {
    size_t val=0, size=sizeof(size_t);
    
    if (sysctlbyname("hw.cachelinesize", &val, &size, NULL, 0) == 0) {
        printf("Cache line size: %ld bytes\n", val);
    }
    if (sysctlbyname("hw.l1dcachesize", &val, &size, NULL, 0) == 0) {
        printf("L1 D-cache: %ld bytes\n", val);
    }
    if (sysctlbyname("hw.l1icachesize", &val, &size, NULL, 0) == 0) {
        printf("L1 I-cache: %ld bytes\n", val);
    }
    if (sysctlbyname("hw.l2cachesize", &val, &size, NULL, 0) == 0) {
        printf("L2 cache: %ld bytes\n", val);
    }
    // On some systems this may be 0 (e.g., certain Apple Silicon configs)
    if (sysctlbyname("hw.l3cachesize", &val, &size, NULL, 0) == 0 && val != 0) {
        printf("L3 cache: %ld bytes\n", val);
    }

    return 0;
}
#endif
