#include "types.h"

void fn_801B740C(u32, s32, u32);

s32 fn_801D5BF8(u32 arg0, u32 arg1, u32 arg2) {
    u32 obj;
    u32 ptr;
    u32 p;
    s32 i;
    s32 n;
    u32 c;

    obj = *(u32 *)(arg0 + 0x1FB8);
    p = *(u32 *)obj;
    if (p == 0) {
        return 0;
    }
    c = arg2 >> 2;
    n = c > 0x10 ? 0x10 : c;
    ptr = arg1;
    i = 0;
    while (i < n) {
        fn_801B740C(p, i, ptr);
        ptr += 4;
        i++;
    }
    return n;
}
