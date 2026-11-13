#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022CD48;
__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern s32 lbl_80385F20;
extern f32 lbl_80385F24;
extern u32 lbl_80385F2C;
extern s32 lbl_80385F34;
extern s16 lbl_80385F3C;
extern const f32 lbl_803885C8;
extern const f32 lbl_803885E8;
extern const f32 lbl_80388600;
extern f32 lbl_80388604;

extern M2C_UNK fn_8018AFDC(...);
extern M2C_UNK fn_8018B01C(...);
extern M2C_UNK fn_8018AF44(...);
extern M2C_UNK fn_8018A7C0(...);
extern M2C_UNK fn_8018A740(...);
extern M2C_UNK fn_8018A940(...);
u32 fn_800916E8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1) {
    f32 temp_f0;
    f32 var_f0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r4_2;
    s16 temp_r8;
    s32 temp_r0;
    s32 var_r29;
    s32 var_r3;
    s32 var_r6;
    s8 var_r7;
    u32 temp_r4;
    u32 var_r24;
    void *temp_r30;
    void *var_r31;
    u32 b0;

    u32 saved_reg_r31;
    var_r31 = (void *) (saved_reg_r31);
    var_r24 = arg0;
    var_r29 = -1;
    if (((u32) lbl_80385F2C != 0U) && ((s32) arg1 >= 0) && ((s32) arg1 < 0x115)) {
        temp_r30 = (u8 *)&lbl_8022CD48 + (arg1 * 0x18);
        if (!(M2C_FIELD(temp_r30, s16 *, 4) & 8)) {
            var_r6 = 0;
            var_r3 = lbl_80385F20;
loop_8:
            if ((var_r6 < 0x80) && ((s16) M2C_FIELD(((u8 *)&lbl_802C07B0 + (var_r3 * 0x74)), s16 *, 0x24) != 0)) {
                if (var_r3 >= 0x80) {
                    var_r3 = 0;
                }
                var_r6 += 1;
                var_r3 += 1;
                goto loop_8;
            }
            if (var_r6 < 0x80) {
                lbl_80385F20 = var_r3;
            } else {
                lbl_80385F3C = 1;
                if (((s16) M2C_FIELD(&lbl_802C07B0, s16 *, 0x24) == 2) || ((s16) M2C_FIELD(&lbl_802C07B0, s16 *, 0x24) == 3)) {
                    temp_r4 = lbl_80385F20 * 0x74;
                    fn_8018A940((u32) ((u8 *)&lbl_802C07B0 + temp_r4), temp_r4, (u32) &lbl_802C07B0);
                }
                var_r3 = lbl_80385F20;
                *((u8 *)&lbl_802C07B0 + 0x24 + (var_r3 * 0x74)) = 0;
            }
            temp_r0 = lbl_80385F20 + 1;
            lbl_80385F20 = temp_r0;
            if (temp_r0 >= 0x80) {
                lbl_80385F20 = 0;
            }
            temp_r8 = M2C_FIELD(temp_r30, s16 *, 4);
            var_r31 = (u8 *)&lbl_802C07B0 + (var_r3 * 0x74);
            M2C_FIELD(var_r31, s16 *, 0x30) = (s16) arg1;
            var_r7 = 0;
            M2C_FIELD(var_r31, s16 *, 0x2C) = (s16) (M2C_FIELD(temp_r30, s16 *, 0) + arg3);
            var_r29 = var_r3;
            M2C_FIELD(var_r31, s16 *, 0x2E) = (s16) M2C_FIELD(temp_r30, s16 *, 2);
            M2C_FIELD(var_r31, s16 *, 0x24) = 2;
            M2C_FIELD(var_r31, s8 *, 0x26) = 0;
            M2C_FIELD(var_r31, s8 *, 0x27) = 0;
            if (temp_r8 & 2) {
                var_r7 = (((u32) temp_r8 >> 6U) & 1) + 1;
            }
            temp_r4_2 = M2C_FIELD(temp_r30, s16 *, 4);
            M2C_FIELD(var_r31, s8 *, 0x28) = var_r7;
            M2C_FIELD(var_r31, u8 *, 0x29) = (u8) (((u32) temp_r4_2 >> 4U) & 1);
            temp_f0 = farg0 * M2C_FIELD(temp_r30, f32 *, 8);
            M2C_FIELD(var_r31, s32 *, 0x44) = 0;
            M2C_FIELD(var_r31, s8 *, 0x2A) = 0;
            M2C_FIELD(var_r31, s16 *, 0x32) = 0;
            M2C_FIELD(var_r31, f32 *, 0x4C) = temp_f0;
            M2C_FIELD(var_r31, f32 *, 0x50) = temp_f0;
            if (!(temp_r4_2 & 4)) {
                var_r24 = 0;
            }
            M2C_FIELD(var_r31, s16 *, 0x34) = (s16) arg2;
            M2C_FIELD(var_r31, s32 *, 8) = -1;
            ((s32)0);
            if (farg1 == lbl_803885E8) {
                temp_r0_2 = arg2 & ~-((fn_8018A740(0) == 0) & 1);
                if ((s8) M2C_FIELD(var_r31, u8 *, 0x29) != 0) {
                    var_f0 = lbl_803885C8;
                } else {
                    var_f0 = lbl_80385F24;
                }
                fn_8018A7C0((u32) (u16) (M2C_FIELD(temp_r30, s16 *, 0) + arg3), (u32) (u16) (M2C_FIELD(temp_r30, s16 *, 2) + var_r24), (u32) temp_r0_2, 0U, (u32) var_r31, farg0 * M2C_FIELD(temp_r30, f32 *, 8) * var_f0);
                if (fn_8018AF44(var_r31) == 0) {
                    fn_8018B01C((s32) var_r31);
                }
            } else {
                temp_r0_3 = arg2 & ~-((fn_8018A740(0) == 0) & 1);
                if ((s8) M2C_FIELD(var_r31, u8 *, 0x29) != 0) {

                }
                fn_8018AFDC((s32) (u16) (M2C_FIELD(temp_r30, s16 *, 0) + arg3), (s32) (u16) (M2C_FIELD(temp_r30, s16 *, 2) + var_r24), (s32) temp_r0_3, 0, (s32) ((lbl_80388600 * farg1) / lbl_80388604), (s32) var_r31, ((s32)0));
            }
            M2C_FIELD(var_r31, s32 *, 0x68) = (s32) lbl_80385F34;
            lbl_80385F34 = (lbl_80385F34 + 1) & 0x7FFF;
            M2C_FIELD(var_r31, u32 *, 0x6C) = arg4;
            if (arg4 != 0) {
                M2C_FIELD(var_r31, s32 *, 0x70) = (s32) M2C_FIELD(arg4, M2C_UNK *, 0);
            }
            if (fn_8018AF44(var_r31) != 0) {
                var_r29 = -1;
                M2C_FIELD(var_r31, s16 *, 0x24) = 0;
            }
        }
    }
    if (var_r29 >= 0) {
        var_r29 = M2C_FIELD(var_r31, s32 *, 0x68);
    }
    return (u32) var_r29;
}
