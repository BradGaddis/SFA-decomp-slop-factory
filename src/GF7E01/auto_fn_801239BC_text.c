#include "types.h"

s32 fn_8001EEC0(u8 *);
void fn_801149DC(u8 *);
void fn_80115344(u8 *);
void fn_80020FD4(u8 *, s32, u8 *, u8 *);
void fn_800EB088(u8 *, u32, s32, s32);

extern const f32 lbl_8038A7F4;

u32 fn_801239BC(u8 *arg0, u8 *arg1, u8 *arg2)
{
    s32 temp_r3;
    s16 temp_r0;

    if (arg1[0x2A] == 5) {
        return 1;
    }
    if (*(u16 *)(arg0 + 0x100) & 0x6000) {
        return 0;
    }
    if (*(s16 *)(arg0 + 0xDE) < 0) {
        return 0;
    }
    if (*(u16 *)(arg0 + 0x100) & 0x8000) {
        temp_r3 = fn_8001EEC0(arg1);
        temp_r0 = *(s16 *)(arg0 + 0xDE);
        if (temp_r3 > temp_r0) {
            *(s16 *)(arg0 + 0xDE) = 0;
        } else {
            *(s16 *)(arg0 + 0xDE) = temp_r0 - temp_r3;
        }
        if (temp_r3 > 0) {
            *(f32 *)(arg0 + 0xE8) = lbl_8038A7F4;
        }
        if (*(s16 *)(arg0 + 0xDE) <= 0) {
            *(u16 *)(arg0 + 0x100) |= 0x6000;
            fn_801149DC(arg1 + 4);
            *(u8 *)(arg0 + 0xFE) = 2;
            if (*(u16 *)(arg0 + 0x100) & 0x80) {
                fn_80115344(arg0);
            }
            fn_80020FD4(arg0, 6, arg1, arg2);
        } else {
            fn_800EB088(arg2 + 8, arg1[0x2A], 5, 0);
        }
    }
    return 0;
}
