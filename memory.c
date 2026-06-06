#include "viewer.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
unsigned char* alloc_locked_buf(size_t size) {
    unsigned char *buf = malloc(size);
    if (!buf) { 
        perror("malloc"); 
        exit(EXIT_FAILURE); 
    }
    
    if (mlock(buf, size) != 0) {
        fprintf(stderr, "[!] mlock() failed. Data may be swapped.\n");
        fprintf(stderr, "[!] Run: ulimit -l unlimited\n");
    }
    
    return buf;
}
#pragma GCC diagnostic pop
