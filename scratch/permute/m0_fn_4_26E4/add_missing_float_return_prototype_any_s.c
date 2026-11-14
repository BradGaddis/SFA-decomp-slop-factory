#include "types.h"

extern s32 fn_4_316C();                                  /* extern */
extern M2C_UNK fn_4_3B60(); /* extern */
extern M2C_UNK fn_4_411C();                                /* extern */
extern M2C_UNK lbl_802A2B60;

void fn_4_26E4(void *arg0) {
    u8 sp_frame[24] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s16 *)(sp_frame - 0xC))
#define arg_sp18 (*(u16 *)(sp_frame - 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5_2;
    s32 var_r28;
    u32 temp_r3;
    u32 var_r29;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r5;
    u8 *temp_r30;
    u8 *temp_r6;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
        goto block_57;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_57;
    }
  temp_r5 = M2C_FIELD(temp_r6, u8 *, 0x15);
     temp_r6 = (unsigned char *) (&lbl_802A2B60 + (M2C_FIELD(arg0, s32 *, 0x38) * 0x48));
    if ((s8) temp_r5 <= 0) {
        goto block_56;
    }
    var_r29 = 0;
    if ((s8) temp_r5 >= 0x63) {
        goto block_5;
    }
    M2C_FIELD(temp_r6, u8 *, 0x15) = (u8) (M2C_FIELD(temp_r6, u8 *, 0x15) - 1);
block_5:
    fn_4_3B60(M2C_FIELD(arg0, s32 *, 0x38), M2C_FIELD(arg0, s32 *, 0x3C) != 0, &arg_sp30, &arg_sp20, &arg_sp10);
    if (arg_sp10 == 0) {
        goto block_36;
    }
    if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188) != 0) {
        goto block_8;
    }
    var_r3 = 0;
    goto block_34;
block_8:
    if (arg_sp10 == 2) {
        goto block_24;
    }
    if ((arg_sp10 >= 2) != 0) {
        goto block_13;
    }
    if (arg_sp10 == 0) {
        goto block_33;
    }
    if (arg_sp10 >= 0) {
        goto block_15;
    }
    goto block_33;
block_13:
    if (arg_sp10 >= 4) {
        goto block_33;
    }
    goto block_32;
block_15:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
        goto block_22;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 1) {
        goto block_19;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 0) {
        goto block_21;
    }
    goto block_33;
block_19:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 3) {
        goto block_33;
    }
    goto block_23;
block_21:
    var_r3 = fn_8004A790(M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), (u32) &arg_sp30, (u32) (s16) arg_sp24, 0U);
    goto block_34;
block_22:
    /* add `extern f32 fn_80050F24(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_80050F24(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80050F24(M2C_FIELD(&lbl_802A2B60, u32 *, 0x188));
    goto block_34;
block_23:
    var_r3 = fn_80055430((s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), 0);
    goto block_34;
block_24:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
        goto block_33;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 1) {
        goto block_28;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 0) {
        goto block_30;
    }
    goto block_33;
block_28:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 3) {
        goto block_33;
    }
    goto block_31;
block_30:
    var_r3 = fn_8004A790(M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), (u32) &arg_sp30, (u32) (s16) arg_sp24, 1U);
    goto block_34;
block_31:
    var_r3 = fn_80055430((s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), 1);
    goto block_34;
block_32:
    var_r3 = fn_8002C0E8((s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), (s32) &arg_sp30, (s32) (s16) arg_sp24, 0);
    goto block_34;
block_33:
    var_r3 = 0;
block_34:
    var_r29 = var_r3;
    if (var_r3 != 0) {
        goto block_36;
    }
    arg_sp10 = 0;
block_36:
    arg_sp14 = (s16) arg_sp20;
    arg_sp14 = (s16) arg_sp24;
    arg_sp18 = (s16) arg_sp28;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x3C) != 0) {
        goto block_38;
    }
    var_r4 = fn_800796A4((u32) arg0);
    goto block_45;
block_38:
    var_r28 = 0;
    if (fn_4_316C((u8) M2C_FIELD(arg0, s32 *, 0x38)) == 0) {
        goto block_40;
    }
    var_r28 = 1;
block_40:
    temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x38);
    temp_r4 = temp_r5_2 * 0x48;
    temp_r30 = (unsigned char *) (&lbl_802A2B60 + 0xE);
    if ((s8) *(temp_r4 + temp_r30) > 1) {
        goto block_44;
    }
    if ((u8) M2C_FIELD((&lbl_802A2B60 + temp_r5_2), u8 *, 0x143) != 3) {
        goto block_43;
    }
    *(temp_r30 + temp_r4) = 2;
    goto block_44;
block_43:
    *(temp_r30 + temp_r4) = 1;
block_44:
    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x38);
    temp_r3 = fn_80079514((s32) arg0, temp_r4_2, (s32) M2C_FIELD((&temp_r4_2 + lbl_802A2B60), u8 *, 0x143), (s32) &arg_sp30, (s32) &arg_sp14, (s32) var_r29, var_r28);
    var_r4 = temp_r3;
    M2C_FIELD(temp_r3, u8 *, 0xE9) = (u8) *(temp_r30 + (M2C_FIELD(arg0, s32 *, 0x38) * 0x48));
block_45:
    if (arg_sp10 == 3) {
        goto block_53;
    }
    if (arg_sp10 >= 3) {
        goto block_54;
    }
    if (arg_sp10 == 0) {
        goto block_54;
    }
    if (arg_sp10 >= 0) {
        goto block_50;
    }
    goto block_54;
block_50:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) {
        goto block_52;
    }
    fn_800433EC((u32) M2C_FIELD(arg0, s32 *, 0x38), var_r29);
    goto block_55;
block_52:
    fn_80042068((u32) M2C_FIELD(arg0, s32 *, 0x38), var_r29);
    goto block_55;
block_53:
    fn_80042DE4(M2C_FIELD(arg0, s32 *, 0x38), (void *) var_r29);
    goto block_55;
block_54:
    fn_80040EFC(M2C_FIELD(arg0, s32 *, 0x38), (s32) var_r4);
block_55:
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (M2C_FIELD(arg0, s32 *, 0x3C) + 1);
    return;
block_56:
    fn_4_411C();
block_57:
    return;
}
