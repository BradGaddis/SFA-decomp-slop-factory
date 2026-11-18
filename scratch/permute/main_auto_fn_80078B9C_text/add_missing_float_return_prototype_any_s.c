#include "types.h"

extern f32 fn_8001475C();                          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f64 lbl_80388170;
extern const f32 lbl_80388178;
extern f32 lbl_80388190;
extern const f32 lbl_803881A0;
extern const f32 lbl_803881C0;
extern const f32 lbl_803881C8;

u32 fn_80078B9C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp14;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f31;
    s32 temp_r29;
    void *temp_r28;
    void *temp_r5;
    void *temp_r5_2;
    f32 phi_f1;
    u8 *phi_r25;
    u8 *phi_r24;
    f64 phi_f0;
    u8 *phi_r23;
    s32 phi_r29;

    u8 *sp10;
    u8 *spC;
    __typeof__(fn_800134B4(phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw1;
    if ((u32) (M2C_FIELD(arg0, s32 *, 0) + 0x10000) == 0xFFFF) {
        return -1U;
    }
    if (arg1 != 0) {
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_80388178;
        M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_80388178;
        M2C_FIELD(arg0, f32 *, 0x150) = (f32) lbl_80388178;
    }
    if (arg2) {
        M2C_FIELD(arg0, s16 *, 0x154) = M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(arg0, s16 *, 0x156) = (s16) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(arg0, s16 *, 0x158) = (s16) M2C_FIELD(arg2, s16 *, 4);
        M2C_FIELD(arg0, s16 *, 0x158) = 0;
        M2C_FIELD(arg0, s16 *, 0x154) = 0;
        M2C_FIELD(arg0, s16 *, 0x15A) = 0;
        M2C_FIELD(arg0, s16 *, 0x15C) = 0;
        M2C_FIELD(arg0, s16 *, 0x15E) = 0;
        M2C_FIELD(arg0, s16 *, 0x1E6) = 0;
        M2C_FIELD(arg0, s16 *, 0x1E8) = 0;
        M2C_FIELD(arg0, s16 *, 0x1EA) = 0;
        M2C_FIELD(arg0, s16 *, 0x1EC) = 0;
        M2C_FIELD(arg0, s16 *, 0x1EE) = 0;
        M2C_FIELD(arg0, s16 *, 0x1F0) = 0;
    }
    fn_800139B8(arg0 + 0x274, (s32) arg2, 4, (s32) arg1);
    M2C_FIELD(arg0, s16 *, 0x398) = (s16) M2C_FIELD(arg0, s16 *, 0x154);
    M2C_FIELD(arg0, s16 *, 0x39A) = (s16) M2C_FIELD(arg0, s16 *, 0x156);
    M2C_FIELD(arg0, s16 *, 0x39C) = (s16) M2C_FIELD(arg0, s16 *, 0x158);
    temp_r28 = M2C_FIELD(arg0, void **, 0x108);
    /* add `extern f32 fn_8001475C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    phi_f1 = fn_8001475C(arg0 + 0x2A4, arg0 + 0x274);
    if (temp_r28 != NULL) {
        temp_f31 = lbl_80388178;
        phi_r25 = temp_r28;
        phi_r24 = temp_r28;
        phi_r23 = temp_r28;
        phi_r29 = 0;
        do {
            __m2c_bw1 = (fn_800134B4(phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            fn_80014340((*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(phi_r25, s16 *, 0xC8) = 0;
            M2C_FIELD(phi_r25, s16 *, 0xCA) = 0;
            M2C_FIELD(phi_r25, s16 *, 0xCC) = 0;
            fn_800135E8((s32) &sp14, (s32) (phi_r25 + 0xC8), 0, (s32) &sp8);
            M2C_FIELD(phi_r24, f32 *, 0x3C) = sp8;
            M2C_FIELD(phi_r24, f32 *, 0x40) = (float)(u32) (spC);
            M2C_FIELD(phi_r24, f32 *, 0x44) = (float)(u32) (sp10);
            M2C_FIELD(phi_r24, f32 *, 0x80) = sp8;
            M2C_FIELD(phi_r24, f32 *, 0x84) = (float)(u32) (spC);
            M2C_FIELD(phi_r24, f32 *, 0x88) = (float)(u32) (sp10);
            temp_f1 = ((u32) sp10 * (u32) sp10) + ((sp8 * sp8) + ((u32) spC * (u32) spC));
            phi_f1 = temp_f1;
            if (temp_f31 == temp_f1) {
                phi_f0 = lbl_80388170;
            } else {
                phi_f0 = (f64) temp_f1 * __frsqrte(temp_f1);
            }
            temp_r29 = phi_r29 + 1;
            M2C_FIELD(phi_r23, f32 *, 0x6C) = (f32) phi_f0;
            M2C_FIELD(phi_r25, s16 *, 0xB0) = 0;
            M2C_FIELD(phi_r25, s16 *, 0xB2) = 0;
            M2C_FIELD(phi_r25, s16 *, 0xB4) = 0;
            M2C_FIELD(phi_r25, s16 *, 0xE0) = 0;
            M2C_FIELD(phi_r25, s16 *, 0xE2) = 0;
            M2C_FIELD(phi_r25, s16 *, 0xE4) = 0;
            M2C_FIELD(phi_r24, f32 *, 0x1E8) = temp_f31;
            M2C_FIELD(phi_r24, f32 *, 0x1EC) = temp_f31;
            M2C_FIELD(phi_r24, f32 *, 0x1F0) = temp_f31;
            phi_r25 += 6;
            phi_r24 += 0xC;
            phi_r23 += 4;
            phi_r29 = temp_r29;
        } while (temp_r29 < 4);
        M2C_FIELD(temp_r28, f32 *, 0x7C) = (f32) lbl_80388190;
    }
    temp_r5 = M2C_FIELD(arg0, void **, 0x100);
    if ((temp_r5 == NULL) || ((u16) M2C_FIELD(temp_r5, u16 *, 0xEA) == 0)) {
        fn_8008436C((s32) arg0, 0, 0);
        M2C_FIELD(arg0, void **, 0x100) = NULL;
    } else {
        fn_8008436C((s32) arg0, 2, (s32) temp_r5);
    }
    if ((s32) arg3 != 1) {
        M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD(arg0, u8 *, 0x200);
        M2C_FIELD(arg0, u8 *, 0x200) = 0U;
        M2C_FIELD(arg0, s8 *, 0x1FE) = 0x10;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 8;
        M2C_FIELD(arg0, s8 *, 0x367) = 0;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
        M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_803881C0;
        fn_80094D18(M2C_FIELD(arg0, s32 *, 0x32C), 0x10, 0, ((s32)0), ((s32)0), ((s32)0));
        fn_80094D18(arg0 + 0x330, 0x10, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(arg0, s16 *, 0x360) = 0x10;
        M2C_FIELD(arg0, s16 *, 0x362) = 0x10;
        fn_80040EFC((s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), (s32) arg0);
        M2C_FIELD(arg0, u8 *, 0x3A1) = (u8) M2C_FIELD(arg0, u8 *, 0x3A0);
        fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 2U, lbl_80388178);
        M2C_FIELD(arg0, u8 *, 0x3A0) = 2U;
        M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    } else {
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) == 0)) {
            fn_8001D100((s32) &lbl_802A2B60);
        }
        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        temp_r5_2 = (u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48);
        M2C_FIELD(temp_r5_2, s16 *, 0x18) = 0;
        M2C_FIELD(arg0, s8 *, 0x1FE) = 0x15;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
        M2C_FIELD(arg0, s8 *, 0x367) = 1;
        M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_803881C8;
        fn_80094D18(M2C_FIELD(arg0, s32 *, 0x32C), 0x1E, (s32) temp_r5_2, (s32) &lbl_802A2B60, 0, ((s32)0));
        fn_80094D18(arg0 + 0x330, 0x1E, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(arg0, s16 *, 0x360) = 0x1E;
        M2C_FIELD(arg0, s16 *, 0x362) = 0x1E;
    }
    M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_80388178;
    M2C_FIELD(arg0, s8 *, 0x216) = 1;
    fn_8008D4FC(arg0, 1U);
    return 0U;
}
