#include "types.h"

extern u32 fn_80047C18();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802279D8;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387810;
extern const f32 lbl_80387814;
extern const f32 lbl_8038781C;
extern const f32 lbl_8038782C;
extern const f32 lbl_8038783C;
extern const f32 lbl_80387848;
extern f32 lbl_8038788C;
extern f32 lbl_803878E4;
extern f32 lbl_803878E8;
extern const f32 lbl_803878EC;
extern const f32 lbl_803878F0;
extern f32 lbl_803878F4;

u32 fn_8004E25C(u32 arg0) {
    f32 sp38;
    f32 sp34;
    f32 sp30;
    s32 sp1C;
    u32 sp24;
    u32 *sp20;
    M2C_UNK sp28;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_ret;
    f32 temp_ret_2;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_4;
    s32 temp_r3_6;
    s32 temp_r3_8;
    u32 *temp_r3_7;
    u32 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r3_5;
    void *temp_r30;
    s32 phi_r3;
    s32 phi_r4;
    u8 phi_r4_2;
    u32 phi_r3_2;

    temp_r30 = M2C_FIELD(arg0, void **, 0x2C0);
    phi_r3 = (s32) arg0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) == 0) {
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) | 4);
        temp_r3_3 = M2C_FIELD(arg0, u8 *, 0x10D) | 2;
        M2C_FIELD(arg0, u8 *, 0x10D) = temp_r3_3;
        M2C_FIELD(temp_r30, f32 *, 0x8C) = (f32) lbl_8038780C;
        M2C_FIELD(temp_r30, f32 *, 0x88) = (f32) lbl_8038780C;
        M2C_FIELD(temp_r30, f32 *, 0x84) = (f32) lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x3B8) = (f32) lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x3C0) = (f32) lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x3BC) = (f32) lbl_8038780C;
        M2C_FIELD(arg0, s8 *, 0x158) = 0;
        phi_r3 = (s32) temp_r3_3;
    }
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) ((lbl_8038788C * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x204));
    if (M2C_FIELD(arg0, f32 *, 0x204) > lbl_80387808) {
        M2C_FIELD(arg0, f32 *, 0x204) = (f32) lbl_80387808;
    }
    if (M2C_FIELD(arg0, s16 *, 0x268) <= 0) {
        temp_r3_2 = fn_80047C18(arg0, 9);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x2AC);
        phi_r3_2 = temp_r3_2;
        if (temp_r0 != 1) {
            if (temp_r0 < 1) {
                if (temp_r0 < 0) {
                    return temp_r3_2;
                }
                M2C_FIELD(&lbl_802A2D20, s8 *, 2) = 0;
                fn_8009145C(0x112U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_80387808, lbl_8038780C);
                fn_8004827C((s32) arg0);
                fn_800D31D8(arg0 + 0x3DC, 1, M2C_ERROR(/* Read from unset register $r5 */));
                sp8 = 0;
                spC = -1;
                fn_800D335C((u32) &sp10, (u32) &sp8, arg0, 0x12CU, 0U, 0U, 0U, 1U, lbl_80387814);
                sp18 = sp8;
                sp1C = spC;
                fn_800D2D78(&sp18, arg0 + 0x70);
                M2C_FIELD(arg0, s8 *, 0x157) = 0;
                M2C_FIELD(arg0, s8 *, 0x156) = 0;
                temp_r3_4 = M2C_FIELD(arg0, s32 *, 0x3D4);
                if ((temp_r3_4 >= 0) && (fn_80090D98((u32) temp_r3_4) != 0)) {
                    M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
                }
                temp_r3_5 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r3_5 < 4U) {
                    fn_8012632C((s32) temp_r3_5, 2);
                    fn_800472AC((s32) arg0);
                    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x3D4);
                    if ((temp_r3_6 >= 0) && (fn_80090D98((u32) temp_r3_6) != 0)) {
                        M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
                    }
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
                        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                    }
                    fn_800328A8(arg0, 0U, (u32) ((u8 *)&lbl_802279D8 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18)));
                }
                M2C_FIELD(arg0, s8 *, 0xF8) = 1;
                M2C_FIELD(arg0, f32 *, 0x3E4) = (f32) lbl_8038783C;
                temp_r3 = M2C_FIELD(arg0, s32 *, 0x2AC);
                M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (temp_r3 + 1);
                return (u32) temp_r3;
            }
            /* Duplicate return node #38. Try simplifying control flow for better match */
            return phi_r3_2;
        }
        M2C_FIELD(arg0, f32 *, 0x3E4) = (f32) (M2C_FIELD(arg0, f32 *, 0x3E4) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x3E4) < lbl_8038780C) {
            fn_8003CE84((u32) &lbl_802B2900, arg0);
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        /* Duplicate return node #38. Try simplifying control flow for better match */
        return phi_r3_2;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0xF9) != 0) {
        M2C_FIELD(arg0, s8 *, 0xF8) = 1;
        return fn_80047C18(arg0, 1);
    }
    M2C_FIELD(temp_r30, f32 *, 0x84) = (f32) ((lbl_803878E4 * lbl_80385B00) + M2C_FIELD(temp_r30, f32 *, 0x84));
    /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015F068((s32) (lbl_8038781C * fn_8003C844(phi_r3)));
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) ((lbl_803878E8 * temp_ret) + M2C_FIELD(arg0, f32 *, 0x2C8));
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x2C8);
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) -((lbl_80387848 * (lbl_80385B00 * temp_f3)) - temp_f3);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C8));
    M2C_FIELD(temp_r30, f32 *, 0x88) = (f32) ((lbl_803878EC * lbl_80385B00) + M2C_FIELD(temp_r30, f32 *, 0x88));
    temp_ret_2 = fn_8015F068((s32) (lbl_8038781C * fn_8003C844((*( s32 *)(void *)&(temp_ret)))));
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) ((lbl_803878F0 * temp_ret_2) + M2C_FIELD(arg0, f32 *, 0x2CC));
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x2CC);
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) -((lbl_8038788C * (lbl_80385B00 * temp_f3_2)) - temp_f3_2);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2CC));
    M2C_FIELD(temp_r30, f32 *, 0x8C) = (f32) ((lbl_803878F4 * lbl_80385B00) + M2C_FIELD(temp_r30, f32 *, 0x8C));
    temp_f1 = fn_8015F068((s32) (lbl_8038781C * fn_8003C844((*( s32 *)(void *)&(temp_ret_2)))));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x33C);
    temp_f1_2 = lbl_8038782C * temp_f1;
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x340) + temp_f1_2);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x344);
    fn_8004A6E8(arg0, 0U, temp_f1_2, lbl_8038782C);
    phi_r4 = 4;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 2) {
        phi_r4 = 5;
    }
    phi_r3_2 = fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), phi_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) == 0) {
        temp_r3_7 = M2C_FIELD(arg0, u32 **, 0x3DC);
        phi_r4_2 = 0U;
        if ((temp_r3_7 != NULL) && ((u32) *temp_r3_7 == (u32) M2C_FIELD(arg0, u32 *, 0x3E0))) {
            phi_r4_2 = 1U;
        }
        if (phi_r4_2 == 0) {
            sp38 = lbl_8038780C;
            sp34 = lbl_8038780C;
            sp30 = lbl_8038780C;
            if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 1) {
                sp34 = lbl_80387810;
            }
            fn_800D335C((u32) &sp28, arg0 + 0x3DC, arg0, 0x28U, (u32) &sp30, 0U, 0U, 1U, lbl_80387808);
            sp20 = M2C_FIELD(arg0, u32 **, 0x3DC);
            sp24 = M2C_FIELD(arg0, u32 *, 0x3E0);
            fn_800D2EF8(&sp20, arg0 + 0x40);
        }
        temp_r3_8 = M2C_FIELD(arg0, s32 *, 0x2AC);
        M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (temp_r3_8 + 1);
        phi_r3_2 = (u32) temp_r3_8;
    }
    return phi_r3_2;
}
