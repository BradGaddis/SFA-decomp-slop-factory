#include "types.h"

void *memchr(const void *arg0, int arg1, u32 arg2) {
    const u8 *p;

    arg1 = (u8) arg1;
    p = (const u8 *) arg0 - 1;
    arg2++;
    while (--arg2 != 0) {
        if (*++p == (u8) arg1) {
            return (void *) p;
        }
    }
    return NULL;
}
