#include "types.h"

extern s32 __pformatter_801F779C();
extern void __StringWrite();

s32 fn_801F7400(u8 *buf, u32 fmt, u32 ap) {
    struct {
        u8 *ptr;
        s32 len;
        u32 unk8;
    } out;
    s32 n;

    out.ptr = buf;
    out.len = -1;
    out.unk8 = 0;
    n = __pformatter_801F779C(__StringWrite, &out, fmt, ap);
    if (buf != NULL) {
        u32 idx = (u32)-2;

        if ((u32)n < (u32)-1) {
            idx = n;
        }
        buf[idx] = 0;
    }
    return n;
}
