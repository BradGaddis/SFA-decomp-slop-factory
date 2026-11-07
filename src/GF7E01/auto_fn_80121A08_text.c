#include "types.h"

extern u8 *fn_80114BC0(void);
extern u8 *fn_80022CFC(s32 arg0, s32 arg1);

void fn_80121A08(s32 arg0, s32 arg1) {
    u8 *p;
    u8 *q;
    s32 i;

    p = fn_80114BC0();
    if (p == 0) {
        return;
    }
    if (*(s8 *)(p + 0xC0) >= 16) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (*(u32 *)(p + i * 8 + 0x40) == 0) {
            q = fn_80022CFC(arg0, arg1);
            *(u32 *)(p + i * 8 + 0x40) = (u32)q;
            if (*(u32 *)(p + i * 8 + 0x40) == 0) {
                return;
            }
            *(u32 *)(p + i * 8 + 0x44) = *(u32 *)*(u32 **)(p + i * 8 + 0x40);
            return;
        }
    }
}
