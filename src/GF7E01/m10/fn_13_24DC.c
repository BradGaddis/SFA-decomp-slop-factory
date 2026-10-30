#include "types.h"

extern void *fn_8001DBB8(u8);
extern s32 fn_8003711C(s32, s32, void *, u32);

s32 fn_13_24DC(s32 a, u32 b) {
    void *q;
    if ((q = fn_8001DBB8(b)) == 0) {
        return -1;
    }
    return fn_8003711C(a, 0, q, b);
}
