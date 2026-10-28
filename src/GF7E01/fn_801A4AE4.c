#include "types.h"

extern void memset(void *, u32, u32);

void fn_801A4AE4(u32 *p) {
    if (p != 0) {
        p[0] = 0;
        memset(p, 0, 0x3C);
    }
}
