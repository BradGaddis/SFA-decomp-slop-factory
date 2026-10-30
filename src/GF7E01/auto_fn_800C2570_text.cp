#include "types.h"

extern "C" {


extern u8 *lbl_80386118;
extern s32 fn_800C25B8(void);

s32 fn_800C2570(void)
{
    s32 r;
    u8 *p;

    p = lbl_80386118;
    if (p == 0) {
        return -1;
    }
    *(u32 *) (p + 0x38C) = 1;
    r = fn_800C25B8();
    p = lbl_80386118;
    *(u32 *) (p + 0x38C) = 0;
    return r;
}

}
