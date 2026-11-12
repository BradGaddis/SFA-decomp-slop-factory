#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u8 lbl_802A2B60[];
extern u32 lbl_80386410;
extern const f32 lbl_8038A488;
extern const f32 lbl_8038A48C;
extern const f32 lbl_8038A490;
extern const f32 lbl_8038A494;
extern const f32 lbl_8038A498;
extern const f32 lbl_8038A49C;
extern const f32 lbl_8038A4A0;
extern const f32 lbl_8038A4A4;
extern const f32 lbl_8038A4A8;
extern const f32 lbl_8038A4AC;
extern const f32 lbl_8038A4B0;
extern const f32 lbl_8038A4B4;
extern const f32 lbl_8038A4B8;
extern const f32 lbl_8038A4BC;

void fn_80113498();
void fn_80113334();
void fn_80113328();
u32 fn_8003D1D4(void *arg0, u32 arg1, s32 arg2, s32 arg3);
void fn_80020288(u32 arg0, s32 arg1);
void fn_800FADE0(void *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

u32 fn_801131C0(u32 arg0) {
    u32 p;

    p = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        fn_80020288(p, 0);
        M2C_FIELD(p, u32 *, 0x20) = (u32) fn_80113498;
        M2C_FIELD(p, u32 *, 0x2C) = (u32) fn_80113334;
        M2C_FIELD(p, u32 *, 0x28) = (u32) fn_80113328;
        M2C_FIELD(p, u16 *, 6) = (u16) (M2C_FIELD(p, u16 *, 6) | 1);
        lbl_80386410 = p;
        fn_800FADE0((void *) (p + 0x40), 0, 0x10003A14, lbl_8038A488, lbl_8038A48C,
                    lbl_8038A490, lbl_8038A494, lbl_8038A498);
        fn_800FADE0((void *) (p + 0x90), 0, 0x10003A15, lbl_8038A49C, lbl_8038A4A0,
                    lbl_8038A490, lbl_8038A4A4, lbl_8038A4A8);
        fn_800FADE0((void *) (p + 0xE0), 8, 0x10003A16, lbl_8038A4AC, lbl_8038A4B0,
                    lbl_8038A490, lbl_8038A498, lbl_8038A498);
        fn_800FADE0((void *) (p + 0x130), 8, 0x10003A16, lbl_8038A4AC, lbl_8038A4B0,
                    lbl_8038A490, lbl_8038A498, lbl_8038A498);
        M2C_FIELD(p, f32 *, 0x7C) = lbl_8038A4B4;
        M2C_FIELD(p, f32 *, 0xCC) = lbl_8038A4B8;
        M2C_FIELD(p, f32 *, 0x11C) = lbl_8038A4BC;
        M2C_FIELD(p, f32 *, 0x16C) = lbl_8038A4BC;
        M2C_FIELD(p, f32 *, 0x190) = lbl_8038A4B8;
        M2C_FIELD(p, f32 *, 0x194) = lbl_8038A4BC;
        if (lbl_802A2B60[0x13F] == 2) {
            M2C_FIELD(p, u32 *, 0x38) = 3;
        }
        M2C_FIELD(p, u8 *, 0x19C) = 1;
    }
    return p;
}
