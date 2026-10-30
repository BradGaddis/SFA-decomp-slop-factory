#include "types.h"

char* strchr(const char* str, int chr) {
    u8* p = (u8*) str - 1;
    u8 ch = (u8) chr;
    u8 c;

    while ((c = *++p) != 0) {
        if (c == ch) {
            return (char*) p;
        }
    }
    return ch ? NULL : (char*) p;
}
