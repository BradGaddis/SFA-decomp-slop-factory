#include "types.h"

void fn_80160084(u8 *dst, u8 *src, u32 n) {
    while (n--) {
        *dst++ = *src++;
    }
}
