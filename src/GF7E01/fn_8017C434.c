#include "types.h"

extern u8 *fn_8017C468();
u32 fn_8017C434(u32 arg0) {
    u8 *t = fn_8017C468(arg0);
    if (t == 0) return 0;
    return *(u32 *)(t + 0xC);
}
