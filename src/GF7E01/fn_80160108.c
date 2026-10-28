#include "types.h"

void fn_80160108(u8* dst, u8* src, u32 n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}
