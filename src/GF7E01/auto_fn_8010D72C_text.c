#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u8 lbl_802DCC50[];
extern u8 lbl_802A2B60[];
extern u32 lbl_803863E8;

extern const f32 lbl_8038A290;
extern const f32 lbl_8038A294;
extern const f32 lbl_8038A298;
extern const f32 lbl_8038A29C;
extern const f32 lbl_8038A2A0;
extern const f32 lbl_8038A2A4;

void fn_8010E0CC();
void fn_8010D9D4();
void fn_8010D9C8();
u32 fn_8003D1D4(void *arg0, u32 arg1, s32 arg2, s32 arg3);
void fn_80020288(u32 arg0, s32 arg1);
void fn_800FADE0(void *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

void fn_8010D72C(u32 arg0) {
    u32 p;
    u8 *b;
    u8 *a1;
    u8 *a2;
    u8 *a3;
    s32 i;

    p = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        b = lbl_802DCC50;
        a1 = b + 0x260;
        a2 = b + 0x560;
        a3 = b + 0x3E0;
        fn_80020288(p, 0);
        M2C_FIELD(p, u32 *, 0x20) = (u32) fn_8010E0CC;
        M2C_FIELD(p, u32 *, 0x2C) = (u32) fn_8010D9D4;
        M2C_FIELD(p, u32 *, 0x28) = (u32) fn_8010D9C8;
        M2C_FIELD(p, u16 *, 6) = (u16) (M2C_FIELD(p, u16 *, 6) | 1);
        lbl_803863E8 = p;
        for (i = 0; i < 8; i++) {
            *(f32 *) (a3 + i * 0x30 + 0x1C) = lbl_8038A290;
            *(u32 *) (a3 + i * 0x30) = 0;
            *(f32 *) (a1 + i * 0x30 + 0x1C) = lbl_8038A290;
            *(u32 *) (a1 + i * 0x30) = 0;
            *(f32 *) (a2 + i * 0x30 + 0x1C) = lbl_8038A290;
            *(u32 *) (a2 + i * 0x30) = 0;
        }
        fn_800FADE0((void *) (p + 0x90), 5, 0x10003146, lbl_8038A290, lbl_8038A290,
                    lbl_8038A290, lbl_8038A294, lbl_8038A298);
        if (lbl_802A2B60[0x13D] == 0 && lbl_802A2B60[0x13F] != 1) {
            fn_800FADE0((void *) (p + 0x40), 4, 0x100037EC, lbl_8038A290, lbl_8038A290,
                        lbl_8038A290, lbl_8038A29C, lbl_8038A29C);
            fn_800FADE0((void *) (p + 0xE0), 8, 0x100037EB, lbl_8038A290, lbl_8038A290,
                        lbl_8038A290, lbl_8038A2A0, lbl_8038A298);
            fn_800FADE0((void *) (p + 0x130), 0, 0x100037EB, lbl_8038A290, lbl_8038A290,
                        lbl_8038A290, lbl_8038A2A4, lbl_8038A298);
        } else {
            fn_800FADE0((void *) (p + 0x40), 5, 0x10003147, lbl_8038A290, lbl_8038A290,
                        lbl_8038A290, lbl_8038A294, lbl_8038A298);
            fn_800FADE0((void *) (p + 0xE0), 0, 0x100037EB, lbl_8038A290, lbl_8038A290,
                        lbl_8038A290, lbl_8038A2A4, lbl_8038A298);
            fn_800FADE0((void *) (p + 0x130), 0, 0x100037EB, lbl_8038A290, lbl_8038A290,
                        lbl_8038A290, lbl_8038A2A4, lbl_8038A298);
        }
    }
}
