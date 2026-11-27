#include "types.h"

extern void fn_80185370(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_801855BC(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);

extern void fn_80185B24(u32, u32, u32, u32, u32);

#define CNT(a) M2C_FIELD(a, u32 *, 0x70)

void fn_8016B914(u32 arg0, u32 arg1) {
    volatile u8 sp1F;
    volatile s32 sp18;
    volatile u8 *sp1C;
    s32 temp_r6;
    u32 temp_r3;
    s32 c255;
    u8 *temp_r7;
    s32 *r3p;

    temp_r7 = M2C_FIELD(arg0, void **, 0x90);
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (temp_r7 + 0x100);
    if ((u8) M2C_FIELD(temp_r7, u8 *, 0x13) >= 0xFFU) {
        fn_8016BC3C(arg0, arg1);
        return;
    }
    c255 = 0xFF;
    r3p = (s32 *) (arg0 + CNT(arg0) * 4);
    r3p[0xB4 / 4] = M2C_FIELD(arg0, s32 *, 0);
    temp_r6 = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = temp_r6 + 1;
    r3p = (s32 *) (arg0 + CNT(arg0) * 4);
    r3p[0x104 / 4] = temp_r6;
    r3p = (s32 *) (arg0 + CNT(arg0) * 4);
    r3p[0x154 / 4] = c255;
    r3p = (s32 *) (arg0 + CNT(arg0) * 4);
    r3p[0x194 / 4] = (s32) (*M2C_FIELD(arg0, u32 **, 0x84) + 0x1C);
    sp1F = M2C_FIELD(temp_r7, u8 *, 0x13);
    sp18 = (s32) sp1C;
    fn_80185B24(*M2C_FIELD(arg0, u32 **, 0x84), (u32) &sp18, (u32) c255, (u32) temp_r6, (u32) temp_r7);
    if (M2C_FIELD(arg0, u32 *, 0x7C) == 3U) {
        fn_80185370(CNT(arg0), 0xF, 8, 0xC, 0xF, 0, 0, 0, 1, 3);
        fn_801855BC(CNT(arg0), 7, 4, 6, 7, 0, 0, 0, 1, 0, 0, 0);
    } else {
        temp_r3 = CNT(arg0);
        if (temp_r3 == 0) {
            fn_80185370(temp_r3, 0xF, 8, 0xC, 0xF, 0, 0, 0, 1, 3);
            fn_801855BC(CNT(arg0), 7, 4, 6, 7, 0, 0, 0, 1, 0, 0, 0);
        } else {
            fn_80185370(temp_r3, 0xF, 8, 0xC, 0xF, 0, 0, 0, 1, 3);
            fn_801855BC(CNT(arg0), 7, 4, 6, 7, 0, 0, 0, 1, 3, 0, 0);
        }
    }
    ((M2C_UNK (*)(u32)) arg1)(arg0);
    M2C_FIELD(arg0, s32 *, 0) = M2C_FIELD(arg0, s32 *, 0) + 1;
    M2C_FIELD(arg0, u32 *, 0x70) = CNT(arg0) + 1;
    r3p = (s32 *) (arg0 + CNT(arg0) * 4);
    r3p[0xB4 / 4] = 0xFF;
    r3p = (s32 *) (arg0 + CNT(arg0) * 4);
    r3p[0x104 / 4] = 0xFF;
    r3p = (s32 *) (arg0 + CNT(arg0) * 4);
    r3p[0x154 / 4] = c255;
    fn_80185370(CNT(arg0), 0, 6, 7, 0xF, 0, 0, 0, 1, 0);
    fn_801855BC(CNT(arg0), 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
    ((M2C_UNK (*)(u32)) arg1)(arg0);
    M2C_FIELD(arg0, u32 *, 0x70) = CNT(arg0) + 1;
}
