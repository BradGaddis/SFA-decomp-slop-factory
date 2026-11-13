#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern "C" void fn_801603CC(s32 *, s32);
extern "C" void fn_8019557C(s32);
extern "C" u32 fn_8019564C(s32 *);
extern "C" void fn_8017A6A8();
extern "C" u32 fn_8017A6CC();
extern "C" void fn_801956E4(u32, u32);
extern "C" void fn_8017BAAC(u32, s32 *, s32);
extern "C" u32 fn_80017B74();
extern "C" u32 fn_80017B64();
extern "C" void fn_80195794(u32);
extern "C" void fn_801F7320(void *, u8 *, ...);
extern "C" void *fn_801957A8(s32 *);
extern "C" s16 fn_8018A740(void *);
extern "C" void fn_801959DC(s32);
extern "C" void *memset(void *, s32, s32);

extern u8 lbl_802119E4[];
extern u8 lbl_8025A4A8[];
__declspec(section ".sdata") extern f32 lbl_80389144;

typedef struct {
    u32 w[5];
} S20;

extern "C" u32 fn_800C3824(u32 arg0) {
    u8 sp34[0x24];
    S20 sp20;
    S20 spC;
    u32 sp8;
    s32 temp_r30;
    s16 temp_r3_2;

    fn_801603CC((s32 *)&sp20, 0x14);
    sp20.w[0] = 0x700000;
    sp20.w[1] = 0x280;
    sp20.w[2] = 0x1C0;
    sp20.w[3] = 3;
    sp20.w[4] = 1;
    fn_8019557C(0);
    spC = sp20;
    temp_r30 = fn_8019564C((s32 *)&spC);
    fn_8017A6A8();
    if (fn_8017A6CC() < (u32)(sp20.w[1] * sp20.w[2] * 8 + 0x800)) {
        return -1U;
    }
    fn_801956E4(0x11000000, 0x11000001);
    fn_8017BAAC(0x11000000, (s32 *)&sp8, 0);
    memset((void *)sp8, 0, sp20.w[1] * sp20.w[2] * 4);
    fn_8017BAAC(0x11000001, (s32 *)&sp8, 0);
    memset((void *)sp8, 0, sp20.w[1] * sp20.w[2] * 4);
    if (fn_80017B74() + 0x140000 < temp_r30) {
        return -1U;
    }
    sp8 = fn_80017B64();
    fn_80195794(sp8);
    fn_801F7320(sp34, lbl_802119E4,
                (void *)(*(u32 *)(lbl_8025A4A8 + *(u32 *)(arg0 + 0x58) * 0x14)));
    temp_r3_2 = fn_8018A740(fn_801957A8((s32 *)sp34));
    switch (temp_r3_2) {
    case 0:
        fn_801959DC(1);
        break;
    default:
    case 5:
        fn_801959DC(0);
        break;
    }
    *(s32 *)(arg0 + 0xB0) = 1;
    *(s32 *)(arg0 + 0x80) = 0;
    *(s32 *)(arg0 + 0x84) = 1;
    *(f32 *)(arg0 + 0x78) = lbl_80389144;
    return 0U;
}
