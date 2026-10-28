#include "types.h"

u8 *__memrchr(u8 *s, u32 c, u32 n) {
    u8 cc = (u8) c;
    u8 *p = s + n;
    u32 i = n + 1;
    while (--i != 0) {
        if (*--p == cc) { return p; }
    }
    return 0;
}
