#include "types.h"

extern u8 lbl_802A2B60[];

s32 fn_8001F0BC(void *a, u8 b, u8 *c);
s32 fn_80083C70(void *a, s32 b, u16 c, u8 d);
void fn_801089D4(u8 a, u8 b, u8 *c);
void fn_800EB088(u8 *a, u8 b, u8 c, u32 d);
void fn_80109F40(u8 *a, u8 b, u8 c, u32 d);

s32 fn_80083B94(void *arg0, void *arg1, u8 *arg2) {
    s32 r;

    r = fn_80083C70(arg0, fn_8001F0BC(arg1, *(u8 *)((u8 *)arg0 + 0xE6), arg2),
                    *(u16 *)((u8 *)arg1 + 0x28), *(u8 *)((u8 *)arg1 + 0x2A));
    if (r != 0) {
        if (lbl_802A2B60[0x13D] == 1) {
            fn_801089D4(*(u8 *)((u8 *)arg0 + 0xE6), *(u8 *)((u8 *)arg1 + 0x2A),
                        (u8 *)arg0 + 0x13C);
            fn_800EB088(arg2 + 8, *(u8 *)((u8 *)arg1 + 0x2A),
                        *(u8 *)((u8 *)arg0 + 0xE6), 0U);
        }
        if (r == 4) {
            fn_800EB088(arg2 + 8, *(u8 *)((u8 *)arg1 + 0x2A),
                        *(u8 *)((u8 *)arg0 + 0xE6), 1U);
            fn_80109F40(arg2 + 8, *(u8 *)((u8 *)arg1 + 0x2A),
                        *(u8 *)((u8 *)arg0 + 0xE6), 1U);
        }
    }
    return 0;
}
