#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u8 lbl_802A2B60[];
extern u32 lbl_80386400;

extern const f32 lbl_8038A380;
extern const f32 lbl_8038A384;
extern const f32 lbl_8038A388;
extern const f32 lbl_8038A38C;
extern const f32 lbl_8038A390;
extern const f32 lbl_8038A394;
extern const f32 lbl_8038A398;
extern const f32 lbl_8038A39C;
extern const f32 lbl_8038A3A0;
extern const f32 lbl_8038A3A4;
extern const f32 lbl_8038A3A8;
extern const f32 lbl_8038A3AC;
extern const f32 lbl_8038A3B0;
extern const f32 lbl_8038A3B4;
extern const f32 lbl_8038A3B8;
extern const f32 lbl_8038A3BC;
extern const f32 lbl_8038A3C0;
extern const f32 lbl_8038A3C4;
extern const f32 lbl_8038A3C8;
extern const f32 lbl_8038A3CC;
extern const f32 lbl_8038A3D0;
extern const f32 lbl_8038A3D4;
extern const f32 lbl_8038A3D8;
extern const f32 lbl_8038A3DC;
extern const f32 lbl_8038A3E0;
extern const f32 lbl_8038A3E4;
extern const f32 lbl_8038A3E8;

void fn_80111FF8();
void fn_80111718();
void fn_8011170C();
u32 fn_8003D1D4(void *arg0, u32 arg1, s32 arg2, s32 arg3);
void fn_80020288(u32 arg0, s32 arg1);
void fn_800FADE0(void *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

void fn_80111474(u32 arg0) {
    u32 p;

    p = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        fn_80020288(p, 0);
        M2C_FIELD(p, u32 *, 0x20) = (u32) fn_80111FF8;
        M2C_FIELD(p, u32 *, 0x2C) = (u32) fn_80111718;
        M2C_FIELD(p, u32 *, 0x28) = (u32) fn_8011170C;
        M2C_FIELD(p, u16 *, 6) = (u16) (M2C_FIELD(p, u16 *, 6) | 1);
        lbl_80386400 = p;
        M2C_FIELD(p, f32 *, 0x234) = lbl_8038A380;
        M2C_FIELD(p, f32 *, 0x238) = lbl_8038A384;
        M2C_FIELD(p, f32 *, 0x23C) = lbl_8038A388;
        M2C_FIELD(p, u32 *, 0x240) = 0;
        M2C_FIELD(p, u32 *, 0x224) = 0;
        if (lbl_802A2B60[0x13D] == 0 && lbl_802A2B60[0x13F] == 0) {
            fn_800FADE0((void *) (p + 0x40), 0, 0x10003915, lbl_8038A38C, lbl_8038A390,
                        lbl_8038A394, lbl_8038A398, lbl_8038A39C);
            M2C_FIELD(p, f32 *, 0x7C) = lbl_8038A3A0;
            fn_800FADE0((void *) (p + 0x90), 0, 0x10003916, lbl_8038A3A4, lbl_8038A3A8,
                        lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
            fn_800FADE0((void *) (p + 0xE0), 0, 0x10003916, lbl_8038A3B0, lbl_8038A3A8,
                        lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
            fn_800FADE0((void *) (p + 0x130), 4, 0x10003917, lbl_8038A3B4, lbl_8038A3B8,
                        lbl_8038A394, lbl_8038A3BC, lbl_8038A3BC);
            fn_800FADE0((void *) (p + 0x180), 4, 0x10003918, lbl_8038A3B4, lbl_8038A3B8,
                        lbl_8038A394, lbl_8038A3C0, lbl_8038A3C0);
            fn_800FADE0((void *) (p + 0x1D0), 4, 0x100037E9, lbl_8038A3B4, lbl_8038A3B8,
                        lbl_8038A394, lbl_8038A3BC, lbl_8038A3BC);
        } else {
            fn_800FADE0((void *) (p + 0x40), 0, 0x10003919, lbl_8038A3C4, lbl_8038A3C8,
                        lbl_8038A394, lbl_8038A3CC, lbl_8038A3D0);
            fn_800FADE0((void *) (p + 0x90), 0, 0x10003916, lbl_8038A3D4, lbl_8038A3C4,
                        lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
            fn_800FADE0((void *) (p + 0xE0), 0, 0x10003916, lbl_8038A3D8, lbl_8038A3A8,
                        lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
            fn_800FADE0((void *) (p + 0x130), 0, 0x1000391A, lbl_8038A3DC, lbl_8038A3E0,
                        lbl_8038A394, lbl_8038A3C8, lbl_8038A3C8);
            fn_800FADE0((void *) (p + 0x1D0), 4, 0x100037E9, lbl_8038A3E4, lbl_8038A3E8,
                        lbl_8038A394, lbl_8038A3BC, lbl_8038A3BC);
        }
        M2C_FIELD(p, f32 *, 0x220) = *(f32 *) (lbl_802A2B60 + 0x164);
    }
}
