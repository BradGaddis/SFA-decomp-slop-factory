#pragma ppc_unroll_factor_limit 1
#include "types.h"
u32 fn_80014E84();
u8 fn_8003D1D4();
s16 fn_80067C60();
extern u32 fn_8008889C;
extern u32 fn_800888C0;
extern u32 lbl_8020B364;
extern u32 lbl_8022C730;
extern u32 lbl_8022C744;
extern u32 lbl_802B2900;

u8 *fn_800889C4(s32 arg0, s16 arg1, u8 *arg2, u8 *arg3, s32 arg4)
{
    s32 temp_r0;
    u8 *temp_r3;
    u8 *temp_r9;

    temp_r3 = (u8 *)fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400, &lbl_802B2900);
    if (temp_r3 != NULL) {
        (*(u16 *)((u8 *)(temp_r3) + 0xE)) = 0xD0;
        (*(u32 *)((u8 *)(temp_r3) + 0x1C)) = (u32) & lbl_8020B364;
        (*(u16 *)((u8 *)(temp_r3) + 0xC0)) = arg1;
        (*(f32 *)((u8 *)(temp_r3) + 0x80)) = (f32) (*(f32 *)((u8 *)(arg2) + 0x0));
        (*(f32 *)((u8 *)(temp_r3) + 0x84)) = (f32) (*(f32 *)((u8 *)(arg2) + 0x4));
        (*(f32 *)((u8 *)(temp_r3) + 0x88)) = (f32) (*(f32 *)((u8 *)(arg2) + 0x8));
        (*(u32 *)((u8 *)(temp_r3) + 0x90)) = (s32) (*(f32 *)((u8 *)(arg3) + 0x0));
        (*(u32 *)((u8 *)(temp_r3) + 0x94)) = (s32) (*(s16 *)((u8 *)(arg3) + 0x2));
        (*(u32 *)((u8 *)(temp_r3) + 0x98)) = (s32) (*(f32 *)((u8 *)(arg3) + 0x4));
        fn_80014E84(temp_r3 + 0x40, arg3, 4, arg2);
        temp_r0 = arg1 * 0xC;
        temp_r9 = (u8 *)&lbl_8022C744 + temp_r0;
        (*(f32 *)((u8 *)(temp_r3) + 0xC4)) = (f32) *(&temp_r0 + lbl_8022C744);
        (*(f32 *)((u8 *)(temp_r3) + 0xC8)) = (f32) (*(f32 *)((u8 *)(temp_r9) + 0x4));
        (*(f32 *)((u8 *)(temp_r3) + 0xCC)) = (f32) (*(f32 *)((u8 *)(temp_r9) + 0x8));
        (*(u16 *)((u8 *)(temp_r3) + 0xC2)) = fn_80067C60(*(&lbl_8022C730 + (arg1 * 2)), temp_r3, 0, temp_r3 + 0x40, temp_r3 + 0xC4, arg4 | 0x1000, temp_r9);
        (*(u32 *)((u8 *)(temp_r3) + 0x20)) = (u32) & fn_800888C0;
        (*(u32 *)((u8 *)(temp_r3) + 0x28)) = (u32) & fn_8008889C;
    }
    return temp_r3;
}
