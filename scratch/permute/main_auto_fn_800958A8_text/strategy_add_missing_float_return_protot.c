#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022F2E8;
__declspec(section ".data") extern M2C_UNK lbl_8022F2F8;
__declspec(section ".data") extern M2C_UNK lbl_802CD6D0;
extern u8 *lbl_80385190;
extern const f32 lbl_80388660;
extern f32 lbl_80388664;
extern const f32 lbl_80388670;
extern const f32 lbl_80388674;
extern f32 lbl_80388678;

void fn_800958A8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp10;
    f32 temp_f1_3;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    u8 *var_r28;
    s16 spC;
    u8 *sp18;
    f32 temp_f3;
    f32 var_f28;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r5;
    s16 var_r24;
    s16 var_r3_2;
    s32 var_r23;
    u32 var_r3;
    void *temp_r25;
    void *temp_r26;
    void *temp_r6;
    u8 *var_r27;
    f32 temp_f1_2;
    u8 *var_r30;

    f32 temp_f31;
    u8 *sp14;
    var_r3 = arg0;
    ((s32)0);
    if (farg0 != lbl_80388670) {
        if (((s32) var_r3 < 0) || ((s32) var_r3 >= 0xF)) {
            var_r3 = 0;
        }
        temp_r25 = lbl_80385190;
        temp_f3 = M2C_FIELD(arg1, f32 *, 0x2C);
        var_r30 = (u8 *)&lbl_8022F2F8 + (var_r3 * 0xD4);
        sp8 = M2C_FIELD(temp_r25, s16 *, 0xC);
        temp_r5 = M2C_FIELD(temp_r25, s16 *, 0xE);
        /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3_2 = fn_8015F1BC(M2C_FIELD(temp_r25, f32 *, 0) - M2C_FIELD(arg1, f32 *, 0x24), M2C_FIELD(temp_r25, f32 *, 8) - temp_f3, temp_f3) - temp_r5;
        if (var_r3_2 < -0x4000) {
            var_r3_2 = -0x4000;
        } else if (0x4000 < var_r3_2) {
            var_r3_2 = 0x4000;
        }
        temp_f1 = lbl_80388660 * M2C_FIELD(temp_r25, f32 *, 0x30);
        spC = 0;
        spA = (s16) (((f32) var_r3_2 * -((temp_f1 * temp_f1) - lbl_80388664)) + (f32) temp_r5);
        fn_800139B8((s32) ((u8 *)&lbl_802CD6D0 + 0x2C0), (s32) (var_r30 + 0xC0), 4, 0);
        fn_800139B8((s32) ((u8 *)&lbl_802CD6D0 + 0x290), (s32) (var_r30 + 0xC0), 4, 0);
        fn_800131C4(&sp10, var_r30 + 0xB4, lbl_80385190 + 0x2C);
        temp_r3 = M2C_FIELD(var_r30, s16 *, 0xC6);
        if (temp_r3 != 0) {
            fn_80016D70((s32) temp_r3, (s32) arg1, ((s32)0));
        }
        temp_r26 = (u8 *)&lbl_802CD6D0 + 0x260;
        temp_f31 = lbl_80388670;
        var_r28 = var_r30;
        var_r27 = var_r30;
        var_r23 = 0;
        var_r24 = *((u8 *)&lbl_8022F2E8 + (M2C_FIELD(var_r30, s16 *, 0xC8) * 8) + (((s32) ((lbl_80388674 * M2C_FIELD(arg1, f32 *, 0x24)) - (lbl_80388678 * M2C_FIELD(arg1, f32 *, 0x2C))) * 0x16) & 6));
        do {
            temp_f1_2 = M2C_FIELD(var_r30, f32 *, 0x78);
            if (temp_f1_2 > temp_f31) {
                if (temp_f1_2 < lbl_80388664) {
                    var_f28 = farg1;
                } else {
                    var_f28 = farg0;
                }
                if (var_f28 > lbl_80388670) {
                    fn_800139B8((s32) ((u8 *)&lbl_802CD6D0 + 0x260), (s32) &sp8, 4, (s32) var_r28);
                    temp_r6 = (u8 *)&lbl_802CD6D0 + 0x260;
                    temp_f1_3 = M2C_FIELD(var_r30, f32 *, 0x78);
                    M2C_FIELD(&lbl_802CD6D0, f32 *, 0x260) = (f32) (M2C_FIELD(&lbl_802CD6D0, f32 *, 0x260) * temp_f1_3);
                    M2C_FIELD(temp_r6, f32 *, 4) = (f32) (M2C_FIELD(temp_r6, f32 *, 4) * temp_f1_3);
                    M2C_FIELD(temp_r6, f32 *, 8) = (f32) (M2C_FIELD(temp_r6, f32 *, 8) * temp_f1_3);
                    M2C_FIELD(temp_r6, f32 *, 0xC) = (f32) (M2C_FIELD(temp_r6, f32 *, 0xC) * temp_f1_3);
                    M2C_FIELD(temp_r6, f32 *, 0x10) = (f32) (M2C_FIELD(temp_r6, f32 *, 0x10) * temp_f1_3);
                    M2C_FIELD(temp_r6, f32 *, 0x14) = (f32) (M2C_FIELD(temp_r6, f32 *, 0x14) * temp_f1_3);
                    M2C_FIELD(temp_r6, f32 *, 0x18) = (f32) (M2C_FIELD(temp_r6, f32 *, 0x18) * temp_f1_3);
                    M2C_FIELD(temp_r6, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_r6, f32 *, 0x1C) * temp_f1_3);
                    M2C_FIELD(temp_r6, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r6, f32 *, 0x20) * temp_f1_3);
                    fn_80013454(M2C_BITWISE(f32, fn_800134B4(temp_f1_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    temp_r3_2 = M2C_FIELD(var_r27, s16 *, 0xA0);
                    if (temp_r3_2 != 0) {
                        var_r24 = temp_r3_2;
                    }
                    M2C_FIELD(temp_r26, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r26, f32 *, 0x24) + sp10);
                    M2C_FIELD((u32) temp_r26, f32 *, 0x28) = (f32) (M2C_FIELD((u32) temp_r26, f32 *, 0x28) + (u32) sp14);
                    M2C_FIELD((u32) temp_r26, f32 *, 0x2C) = (f32) (M2C_FIELD((u32) temp_r26, f32 *, 0x2C) + (u32) sp18);
                    fn_80016D70((s32) var_r24, (s32) ((u8 *)&lbl_802CD6D0 + 0x260), ((s32)0));
                }
            }
            var_r23 += 1;
            var_r28 += 0xC;
            var_r27 += 2;
            var_r30 += 4;
        } while (var_r23 < 0xA);
    }
}
