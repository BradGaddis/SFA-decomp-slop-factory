#include "types.h"

extern f32 fn_800FAD90();                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215920;
__declspec(section ".data") extern M2C_UNK lbl_8025CDF0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D7E28;
__declspec(section ".data") extern M2C_UNK lbl_802D7E38;
extern s32 lbl_80385B14;
extern const f32 lbl_80389E40;
extern const f32 lbl_80389E44;
extern const f32 lbl_80389E48;
extern const f32 lbl_80389E4C;
extern const f32 lbl_80389E50;
extern const f32 lbl_80389E54;
extern const f32 lbl_80389E58;
extern const f32 lbl_80389E5C;
extern f32 lbl_80389E60;
extern f32 lbl_80389E64;
extern f32 lbl_80389E68;
extern const f32 lbl_80389E6C;
extern const f32 lbl_80389E70;
extern f32 lbl_80389E74;

extern void *memcpy(...);
void fn_801020C8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u32 saved_reg_f30;
    u32 saved_reg_r29;
    u32 saved_reg_r28;
    u8 sp_frame[176] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp8 (*(f32 *)(sp_frame - 0x18))
#define arg_spC (*(f32 *)(sp_frame - 0x14))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(M2C_UNK *)(sp_frame - 0x4))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    f32 temp_f29;
    f32 var_f0;
    f32 var_f31;
    f32 var_f5;
    f64 var_f30;
    s16 var_r28;
    s32 temp_r0_2;
    s32 temp_r14;
    s32 temp_r15;
    s32 temp_r19_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r15;
    s32 var_r23;
    s32 var_r29;
    s8 temp_r17;
    s8 temp_r19;
    u32 temp_r0;
    u32 temp_r0_3;
    u8 temp_r16;
    u8 temp_r18;
    u8 *temp_r18_2;
    u8 *temp_r20;
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *var_r30;

    var_r28 = saved_reg_r28;
    var_r29 = saved_reg_r29;
    var_f30 = saved_reg_f30;
    temp_r15 = lbl_80385B14;
    temp_r14 = temp_r15 * 0x48;
    temp_r16 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D);
    temp_r18 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F);
    temp_r3 = (u8 *)&lbl_802A2B60 + temp_r14;
    temp_r31 = (unsigned char *) (arg0 + 0x40);
    temp_r17 = (s8) M2C_FIELD(temp_r3, u8 *, 0x10);
    temp_r19 = (s8) M2C_FIELD(temp_r3, u8 *, 0x11);
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10)) {
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x168) == 0) {
            if (temp_r15 < 4) {
                if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                    var_f30 = fn_800FAD90((u8 *)&lbl_8025CDF0 + 0x750 + (temp_r15 * 4));
                }
                if (temp_r19 != 0) {
                    if ((s32) temp_r16 == 1) {
                        var_r30 = (u8 *)&lbl_8025CDF0 + 0x450;
                        goto block_11;
                    }
                    if (temp_r18 != 1) {
                        var_r30 = (u8 *)&lbl_8025CDF0 + 0x50;
block_11:
                        if ((u32) (M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r14), s32 *, 0x28) + 0x10000) != 0xFFFF) {
                            var_f31 = lbl_80389E40;
                        } else {
                            var_f31 = lbl_80389E44;
                        }
                        temp_r19_2 = temp_r15 * 4;
                        temp_r18_2 = (unsigned char *) (arg0 + temp_r19_2);
                        temp_r20 = (u8 *)&lbl_8025CDF0 + 0x30;
loop_89:
                        if ((s32) M2C_FIELD(var_r30, s32 *, 0x34) != 0) {
                            var_f0 = lbl_80389E40;
                            var_r29 = 0x01000004;
                            if ((s32) temp_r16 == 1) {
                                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2) {
                                    var_f0 = lbl_80389E48;
                                }
                            }
                            temp_r0 = M2C_FIELD(var_r30, u32 *, 0x30);
                            switch (temp_r0) {      /* switch 1 */
                            case 0:                 /* switch 1 */
                            case 15:                /* switch 1 */
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + (var_f0 + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                if (var_f31 != lbl_80389E40) {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 4);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 8);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0xC);
                                } else {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x20);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x24);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x28);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x2C);
                                }
                                break;
                            case 1:                 /* switch 1 */
                            case 8:                 /* switch 1 */
                            case 16:                /* switch 1 */
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + (var_f0 + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                if (var_f31 != lbl_80389E40) {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 4);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 8);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0xC);
                                } else {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x10);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x14);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x18);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x1C);
                                }
                                break;
                            case 2:                 /* switch 1 */
                            case 17:                /* switch 1 */
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + (var_f0 + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), lbl_80389E4C, lbl_80389E4C, lbl_80389E40, lbl_80389E50 + M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E44);
                                if (var_f31 != lbl_80389E40) {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 4);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 8);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0xC);
                                } else {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x10);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x14);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x18);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x1C);
                                }
                                break;
                            case 3:                 /* switch 1 */
                            case 4:                 /* switch 1 */
                            case 18:                /* switch 1 */
                            case 24:                /* switch 1 */
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + (var_f0 + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                break;
                            case 9:                 /* switch 1 */
                            case 20:                /* switch 1 */
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + ((lbl_80389E54 * var_f0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                break;
                            case 5:                 /* switch 1 */
                            case 12:                /* switch 1 */
                            case 22:                /* switch 1 */
                            case 23:                /* switch 1 */
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = (f32) var_f30;
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + ((lbl_80389E54 * var_f0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                break;
                            case 6:                 /* switch 1 */
                                if (temp_r17 >= 0xF) {
                                    M2C_FIELD(temp_r18_2, s32 *, 0xA0) = 0x1555;
                                } else if (temp_r17 <= 5) {
                                    M2C_FIELD(temp_r18_2, s32 *, 0xA0) = 0x444;
                                } else {
                                    M2C_FIELD(temp_r18_2, s32 *, 0xA0) = 0;
                                }
                                temp_r3_2 = M2C_FIELD(temp_r18_2, s32 *, 0xB0);
                                temp_r0_2 = M2C_FIELD(temp_r18_2, s32 *, 0xA0);
                                if (temp_r3_2 < temp_r0_2) {
                                    var_r0 = 0x1555;
                                    M2C_FIELD(temp_r18_2, s32 *, 0xB0) = (s32) (temp_r3_2 + 0x400);
                                    temp_r3_3 = M2C_FIELD(temp_r18_2, s32 *, 0xB0);
                                    if (temp_r3_3 < 0x1555) {
                                        var_r0 = temp_r3_3;
                                    }
                                    M2C_FIELD(temp_r18_2, s32 *, 0xB0) = var_r0;
                                } else if (temp_r3_2 > temp_r0_2) {
                                    var_r0_2 = 0x444;
                                    M2C_FIELD(temp_r18_2, s32 *, 0xB0) = (s32) (temp_r3_2 - 0x400);
                                    temp_r3_4 = M2C_FIELD(temp_r18_2, s32 *, 0xB0);
                                    if (temp_r3_4 > 0x444) {
                                        var_r0_2 = temp_r3_4;
                                    }
                                    M2C_FIELD(temp_r18_2, s32 *, 0xB0) = var_r0_2;
                                }
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + (var_f0 + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), lbl_80389E58, M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                break;
                            case 10:                /* switch 1 */
                            case 21:                /* switch 1 */
                                if (temp_r17 == 5) {
                                    temp_r3_5 = M2C_FIELD(temp_r18_2, s32 *, 0xD0);
                                    if (temp_r3_5 == (s32) M2C_FIELD(temp_r18_2, s32 *, 0xE0)) {
                                        if (temp_r3_5 == 0) {
                                            M2C_FIELD(temp_r18_2, s32 *, 0xE0) = 0x18;
                                            M2C_FIELD(temp_r18_2, s32 *, 0xD0) = 0x30;
                                        }
                                    }
                                } else if (temp_r17 == 0xF) {
                                    temp_r3_6 = M2C_FIELD(temp_r18_2, s32 *, 0xD0);
                                    if (temp_r3_6 == (s32) M2C_FIELD(temp_r18_2, s32 *, 0xE0)) {
                                        if (temp_r3_6 == 0x18) {
                                            M2C_FIELD(temp_r18_2, s32 *, 0xE0) = 0;
                                            M2C_FIELD(temp_r18_2, s32 *, 0xD0) = 0x18;
                                        }
                                    }
                                } else {
                                    M2C_FIELD(temp_r18_2, s32 *, 0xE0) = 0;
                                }
                                M2C_FIELD(temp_r18_2, s32 *, 0xD0) = (s32) (M2C_FIELD(temp_r18_2, s32 *, 0xD0) - 2);
                                temp_r3_7 = M2C_FIELD(temp_r18_2, s32 *, 0xE0);
                                if ((s32) M2C_FIELD(temp_r18_2, s32 *, 0xD0) <= temp_r3_7) {
                                    M2C_FIELD(temp_r18_2, s32 *, 0xD0) = temp_r3_7;
                                }
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + ((lbl_80389E54 * var_f0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, (f32) M2C_FIELD(temp_r18_2, s32 *, 0xD0), lbl_80389E44);
                                break;
                            case 7:                 /* switch 1 */
                            case 19:                /* switch 1 */
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                if ((s32) temp_r16 == 1) {
                                    var_f5 = lbl_80389E5C;
                                } else {
                                    var_f5 = lbl_80389E60;
                                }
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + (var_f0 + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), var_f5, lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                break;
                            case 25:                /* switch 1 */
                                var_r28 = M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r14), s16 *, 8);
                                if (var_r28 == -1) {
                                    arg_sp8 = lbl_80389E44;
                                    arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                    arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                    arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                    arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                    fn_800FAE3C((M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2))) - lbl_80389E64, M2C_FIELD(var_r30, f32 *, 4) + (var_f0 + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), lbl_80389E68, lbl_80389E6C, lbl_80389E70, lbl_80389E40, lbl_80389E44);
                                } else {
                                    arg_sp8 = lbl_80389E44;
                                    arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                    arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                    arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                    arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                    fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + (var_f0 + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2))), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                }
                                break;
                            case 13:                /* switch 1 */
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                if (temp_r17 <= 5) {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x30);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(temp_r20, f32 *, 4);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(temp_r20, f32 *, 8);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r20, f32 *, 0xC);
                                } else {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(temp_r20, f32 *, 0x10);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(temp_r20, f32 *, 0x14);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(temp_r20, f32 *, 0x18);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r20, f32 *, 0x1C);
                                }
                                break;
                            case 14:                /* switch 1 */
                                arg_sp8 = lbl_80389E44;
                                arg_spC = M2C_FIELD(var_r30, f32 *, 0x20);
                                arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
                                arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
                                arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
                                fn_800FAE3C(M2C_FIELD(var_r30, f32 *, 0) + (lbl_80389E40 + *((u8 *)&lbl_802D7E28 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 4) + (lbl_80389E40 + *((u8 *)&lbl_802D7E38 + temp_r19_2)), M2C_FIELD(var_r30, f32 *, 8), M2C_FIELD(var_r30, f32 *, 0x10), M2C_FIELD(var_r30, f32 *, 0x14), lbl_80389E40, lbl_80389E40, lbl_80389E44);
                                if (0xF <= temp_r17) {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_8025CDF0, f32 *, 0x30);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(temp_r20, f32 *, 4);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(temp_r20, f32 *, 8);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r20, f32 *, 0xC);
                                } else {
                                    M2C_FIELD(temp_r31, f32 *, 0x30) = (f32) M2C_FIELD(temp_r20, f32 *, 0x10);
                                    M2C_FIELD(temp_r31, f32 *, 0x34) = (f32) M2C_FIELD(temp_r20, f32 *, 0x14);
                                    M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) M2C_FIELD(temp_r20, f32 *, 0x18);
                                    M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r20, f32 *, 0x1C);
                                }
                                break;
                            }
                            temp_r0_3 = M2C_FIELD(var_r30, u32 *, 0x30);
                            switch (temp_r0_3) {    /* switch 2 */
                            case 0:                 /* switch 2 */
                            case 1:                 /* switch 2 */
                            case 2:                 /* switch 2 */
                            case 15:                /* switch 2 */
                            case 16:                /* switch 2 */
                            case 17:                /* switch 2 */
                                temp_f29 = lbl_80389E44;
                                var_r15 = 0;
                                var_r23 = 0;
                                do {
                                    M2C_FIELD(temp_r31, s32 *, 0x28) = var_r23;
                                    if (var_r15 == 3) {
                                        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - temp_f29);
                                    }
                                    fn_8016F89C((u32) temp_r31);
                                    var_r15 += 1;
                                    var_r23 += 0x4000;
                                } while (var_r15 < 4);
                                break;
                            case 3:                 /* switch 2 */
                            case 18:                /* switch 2 */
                                fn_8016F89C((u32) temp_r31);
                                M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_80389E74;
                                fn_8016F89C((u32) temp_r31);
                                break;
                            case 4:                 /* switch 2 */
                                fn_8016F89C((u32) temp_r31);
                                break;
                            case 5:                 /* switch 2 */
                            case 12:                /* switch 2 */
                            case 22:                /* switch 2 */
                            case 23:                /* switch 2 */
                                fn_8016F89C((u32) temp_r31);
                                break;
                            case 6:                 /* switch 2 */
                                fn_8016F89C((u32) temp_r31);
                                break;
                            case 7:                 /* switch 2 */
                            case 13:                /* switch 2 */
                            case 14:                /* switch 2 */
                            case 19:                /* switch 2 */
                                fn_8016F89C((u32) temp_r31);
                                break;
                            case 8:                 /* switch 2 */
                            case 24:                /* switch 2 */
                                fn_8016F89C((u32) temp_r31);
                                break;
                            case 9:                 /* switch 2 */
                            case 10:                /* switch 2 */
                            case 20:                /* switch 2 */
                            case 21:                /* switch 2 */
                                fn_8016F89C((u32) temp_r31);
                                break;
                            case 25:                /* switch 2 */
                                if (var_r28 == -1) {
                                    fn_8016F89C((u32) temp_r31);
                                } else {
                                    fn_800FB6B8((u32) temp_r31, (u32) var_r28, 2U, lbl_80389E64);
                                }
                                break;
                            }
                            var_r30 += 0x40;
                            goto loop_89;
                        }
                        M2C_STRUCT_COPY((s32) &arg_sp1C + 4, (s32) (&lbl_80215920 - 4) + 4, 0x60);
                        if ((s32) temp_r16 != 1) {
                            fn_8017FB70((s32) &arg_sp20, 3, var_r29);
                        }
                    }
                }
            }
        }
    }
}
