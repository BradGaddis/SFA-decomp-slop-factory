#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D2AA8;
extern M2C_UNK lbl_80386170;
extern u32 *lbl_80386220;
extern const f32 lbl_803897A0;
extern const f32 lbl_803897B8;
extern f32 lbl_803897DC;
extern f32 lbl_803897E0;

    extern M2C_UNK __m2c_bw1;
u32 fn_800EB088(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 __m2c_bw1;
    M2C_UNK sp8;
    f32 temp_f1;
    s32 temp_r3;
    s32 var_r0;
    s32 var_r25;
    u32 *var_r29;
    u32 temp_r27;
    u32 var_r30;
    u32 var_r31;
    u32 var_r3;
    u8 temp_r0;
    u8 var_r24;
    u8 var_r5;
    u8 var_r5_2;
    u8 var_r6;
    u8 var_r6_2;

    var_r3 = arg0;
    temp_r27 = var_r3;
    var_r31 = arg1;
    var_r30 = arg2;
    if (arg3 != 0) {
        goto block_12;
    }
    __m2c_bw1 = (fn_800D335C((u32) &sp8, (u32) &lbl_80386170, 0U, 0x1C0U, 0U, 0U, 0U, 1U, lbl_803897A0));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    var_r3 = M2C_FIELD(&lbl_80386170, u32 *, 0);
    var_r6 = 0;
    if (var_r3 == 0) {
        goto block_4;
    }
    if ((u32) M2C_FIELD(var_r3, M2C_UNK *, 0) != (u32) M2C_FIELD(&lbl_80386170, u8 ***, 4)) {
        goto block_4;
    }
    var_r6 = 1;
block_4:
    if (var_r6 == 0) {
        goto block_45;
    }
    var_r6_2 = 0;
    if (var_r3 == 0) {
        goto block_8;
    }
    if ((u32) M2C_FIELD(var_r3, M2C_UNK *, 0) != (u32) M2C_FIELD(&lbl_80386170, u8 ***, 4)) {
        goto block_8;
    }
    var_r6_2 = 1;
block_8:
    if (var_r6_2 == 0) {
        goto block_10;
    }
    goto block_11;
block_10:
    var_r3 = 0;
block_11:
    return fn_800E9D24(var_r3, temp_r27, var_r31, var_r30, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_12:
    var_r29 = lbl_80386220;
    var_r5 = 0;
    if (var_r29 == NULL) {
        goto block_15;
    }
    var_r3 = (u32) &lbl_80386220;
    if ((u32) *var_r29 != (u32) M2C_FIELD((u32) &lbl_80386220, u32 *, 4)) {
        goto block_15;
    }
    var_r5 = 1;
block_15:
    if (var_r5 == 0) {
        goto block_45;
    }
    var_r5_2 = 0;
    if (var_r29 == NULL) {
        goto block_19;
    }
    var_r3 = (u32) &lbl_80386220;
    if ((u32) *var_r29 != (u32) M2C_FIELD((u32) &lbl_80386220, u32 *, 4)) {
        goto block_19;
    }
    var_r5_2 = 1;
block_19:
    if (var_r5_2 == 0) {
        goto block_21;
    }
    goto block_22;
block_21:
    var_r29 = NULL;
block_22:
    if ((s32) var_r31 < 0) {
        goto block_24;
    }
    if ((s32) var_r31 < 4) {
        goto block_25;
    }
block_24:
    var_r31 = 4;
block_25:
    if ((s32) var_r30 < 0) {
        goto block_27;
    }
    if ((s32) var_r30 < 4) {
        goto block_28;
    }
block_27:
    var_r30 = 4;
block_28:
    if ((s32) var_r31 == (s32) var_r30) {
        goto block_45;
    }
    var_r3 = (u32) &lbl_802D2AA8;
    var_r24 = 0;
    var_r25 = 0;
loop_30:
    if (var_r25 != (s32) var_r31) {
        goto block_33;
    }
    var_r3 = fn_80060A38(lbl_803897E0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((s32) var_r3 != 0) {
        goto block_33;
    }
    var_r24 |= 1 << var_r25;
block_33:
    var_r25 += 1;
    if (var_r25 < 4) {
        goto loop_30;
    }
    if (var_r24 == 0) {
        goto block_45;
    }
    temp_r3 = M2C_FIELD(var_r29, s32 *, 0x360);
    var_r0 = 9;
    if (temp_r3 == 0) {
        goto block_37;
    }
    var_r0 = temp_r3 - 1;
block_37:
    M2C_FIELD(var_r29, s32 *, 0x360) = var_r0;
    var_r3 = (u32) (var_r29 + ((M2C_FIELD(var_r29, s32 *, 0x360) * 0x50) + 0x40));
    M2C_FIELD(var_r3, f32 *, 4) = (f32) lbl_803897B8;
    M2C_FIELD(var_r3, u8 *, 0x14) = var_r24;
    if (temp_r27 == 0) {
        goto block_39;
    }
    M2C_FIELD(var_r3, f32 *, 8) = (f32) M2C_FIELD(temp_r27, f32 *, 0);
    M2C_FIELD(var_r3, f32 *, 0xC) = (f32) M2C_FIELD(temp_r27, f32 *, 4);
    M2C_FIELD(var_r3, f32 *, 0x10) = (f32) M2C_FIELD(temp_r27, f32 *, 8);
block_39:
    M2C_FIELD(var_r3, s8 *, 0x15) = (s8) var_r30;
    M2C_FIELD(var_r3, u8 *, 0x16) = (u8) arg3;
    temp_r0 = M2C_FIELD(var_r3, u8 *, 0x16);
    if ((s8) temp_r0 == 0) {
        goto block_43;
    }
    if ((s8) temp_r0 < 0) {
        goto block_45;
    }
    if ((s8) temp_r0 >= 4) {
        goto block_45;
    }
    goto block_44;
block_43:
    M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_803897DC;
    return var_r3;
block_44:
    M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_803897DC;
block_45:
    return var_r3;
}
