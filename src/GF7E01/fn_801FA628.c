#include "types.h"

char *fn_801FA628(const char *str, const char *substr) {
    u32 a;
    u32 b;
    const u8 *p = (const u8 *) str - 1;
    u32 first;
    const u8 *s;
    const u8 *t;

    if (substr == NULL) {
        return (char *) str;
    }
    first = *(const u8 *) substr;
    if (first == 0) {
        return (char *) str;
    }
    while ((a = *++p) != 0) {
        if (a == first) {
            s = p - 1;
            t = (const u8 *) substr - 1;
            do {
                a = *++s;
                b = *++t;
            } while (a == b && a != 0);
            if (b == 0) {
                return (char *) p;
            }
        }
    }
    return NULL;
}
