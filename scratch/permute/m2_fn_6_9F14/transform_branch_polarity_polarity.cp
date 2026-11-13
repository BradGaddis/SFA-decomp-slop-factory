#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800A0DB8(M2C_UNK);
extern "C" M2C_UNK fn_801F6038(M2C_UNK, M2C_UNK);

extern "C" M2C_UNK fn_6_A540(M2C_UNK, M2C_UNK);                     /* extern */
extern "C" M2C_UNK fn_6_AD04(M2C_UNK, M2C_UNK, void *, f32);             /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f64 lbl_6_rodata_570;
__declspec(section ".data") extern f32 lbl_6_rodata_738;
extern "C" M2C_UNK lbl_802995E0;
extern "C" M2C_UNK lbl_8029E460;

extern "C" s32 fn_6_9F14(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_8;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_6;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_10;
    s32 var_r0_11;
    s32 var_r0_12;
    s32 var_r0_13;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r0_7;
    s32 var_r0_8;
    s32 var_r0_9;
    s32 var_r28;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r29_3;
    s32 var_r30;
    s32 var_r31;
    s32 var_r4_2;
    s8 var_r26;
    s8 var_r26_2;
    s8 var_r26_3;
    s8 var_r26_4;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_9;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_14;
    u32 temp_r3_15;
    u32 temp_r3_16;
    u32 temp_r3_17;
    u32 temp_r3_18;
    u32 temp_r3_19;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 var_r4;
    u32 var_r4_3;
    u32 var_r4_4;
    u32 var_r4_5;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x104);
    if (!(temp_r0 == 0)) {
        return 0;
    }
        goto block_13;
        }
        if (M2C_FIELD(arg0, f32 *, 0x124) == lbl_6_rodata_514) {
        goto block_8;
        }
        if (temp_r0 <= 0) {
        goto block_4;
        }
        var_r0 = 1;
        goto block_5;
        block_4:
        var_r0 = temp_r0 >> 0x1F;
        block_5:
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x110);
        if (temp_r3 == var_r0) {
        goto block_7;
        }
        M2C_FIELD(arg0, s32 *, 0x110) = (s32) -temp_r3;
        block_7:
        M2C_FIELD(arg0, s32 *, 0x11C) = (s32) ((M2C_FIELD(arg0, s32 *, 0x114) + (M2C_FIELD(arg0, s32 *, 0x11C) + (M2C_FIELD(arg0, s32 *, 0x110) * 0xC2))) - M2C_FIELD(arg0, s32 *, 0x118));
        M2C_FIELD(arg0, s32 *, 0x114) = (s32) M2C_FIELD(arg0, s32 *, 0x118);
        M2C_FIELD(arg0, s32 *, 0x108) = (s32) (M2C_FIELD(arg0, s32 *, 0x108) - M2C_FIELD(arg0, s32 *, 0x104));
        goto block_12;
        block_8:
        M2C_FIELD(arg0, s32 *, 0x120) = 0x1E;
        M2C_FIELD(arg0, s32 *, 0x108) = (s32) -M2C_FIELD(arg0, s32 *, 0x104);
        M2C_FIELD(arg0, u32 *, 0x10C) = fn_801F6038(M2C_FIELD(arg0, s32 *, 0x104), arg1);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x104);
        if (temp_r0_2 <= 0) {
        goto block_10;
        }
        var_r0_2 = 1;
        goto block_11;
        block_10:
        var_r0_2 = temp_r0_2 >> 0x1F;
        block_11:
        M2C_FIELD(arg0, s32 *, 0x110) = var_r0_2;
        M2C_FIELD(arg0, s32 *, 0x114) = 0;
        M2C_FIELD(arg0, s32 *, 0x11C) = (s32) (M2C_FIELD(arg0, s32 *, 0x110) * 0xC2);
        block_12:
        M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_6_rodata_514;
        M2C_FIELD(arg0, s32 *, 0x104) = 0;
        goto block_15;
        block_13:
        if ((s32) M2C_FIELD(arg0, u32 *, 0x10C) != 0) {
        goto block_15;
block_15:
    temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x10C) * M2C_FIELD(arg0, s32 *, 0x120);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x124) != (f32) temp_r0_3) {
        goto block_29;
    }
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) temp_r0_3;
    temp_r29 = M2C_FIELD(arg0, s32 *, 0x108);
    var_r26 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7);
    if (temp_r29 != 0) {
        goto block_18;
    }
    goto block_28;
block_18:
    var_r30 = 0;
    if (temp_r29 <= 0) {
        goto block_20;
    }
    var_r0_3 = 1;
    goto block_21;
block_20:
    var_r0_3 = temp_r29 >> 0x1F;
block_21:
    var_r4 = var_r0_3 + var_r26 + 8;
    temp_r3_2 = var_r4 >> 0x1FU;
    temp_r0_4 = (var_r4 << 0x1D) - temp_r3_2;
    var_r26 = ((temp_r0_4 << 3) | (temp_r0_4 >> 0x1DU)) + temp_r3_2;
    goto loop_26;
block_22:
    if (temp_r29 <= 0) {
        goto block_24;
    }
    var_r0_4 = 1;
    goto block_25;
block_24:
    var_r0_4 = temp_r29 >> 0x1F;
block_25:
    temp_r3_3 = var_r0_4 + var_r26 + 8;
    temp_r3_4 = temp_r3_3 >> 0x1FU;
    temp_r0_5 = (temp_r3_3 << 0x1D) - temp_r3_4;
    var_r26 = ((temp_r0_5 << 3) | (temp_r0_5 >> 0x1DU)) + temp_r3_4;
loop_26:
    if ((s8) M2C_FIELD((&var_r26 + lbl_8029E460), u8 *, 0xBA) == 0) {
        goto block_22;
    }
    temp_ret = fn_801F6038(temp_r29, (s32) var_r4);
    *((s32 *) &temp_r3_5) = temp_ret;
    var_r4 = (u32) (u64) temp_ret;
    var_r30 += 1;
    if (var_r30 < (s32) temp_r3_5) {
        goto block_22;
    }
block_28:
    M2C_FIELD(&lbl_802995E0, u8 *, 7) = (u8) var_r26;
    M2C_FIELD(&lbl_802995E0, s8 *, 6) = var_r26;
    M2C_FIELD(arg0, u32 *, 0x10C) = 0U;
    M2C_FIELD(arg0, s32 *, 0x108) = 0;
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_6_rodata_514;
    return 0;
block_29:
    fn_800A0DB8((s32) &lbl_6_rodata_570);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x11C);
    var_r4_2 = temp_r4 ^ 0x80000000;
    var_r31 = 0;
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (((f32) temp_r4 * M2C_ERROR(/* Read from unset register $f1 */)) + (f32) M2C_FIELD(arg0, s32 *, 0x114));
    var_r28 = M2C_FIELD(arg0, s32 *, 0x118);
    goto loop_37;
block_30:
    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x118);
    if (temp_r3_6 <= 0) {
        goto block_32;
    }
    var_r0_5 = 1;
    goto block_33;
block_32:
    var_r0_5 = temp_r3_6 >> 0x1F;
block_33:
    var_r31 -= var_r0_5;
    if (temp_r3_6 <= 0) {
        goto block_35;
    }
    var_r0_6 = 1;
    goto block_36;
block_35:
    var_r0_6 = temp_r3_6 >> 0x1F;
block_36:
    var_r28 -= var_r0_6 * 0xC2;
loop_37:
    temp_ret_2 = fn_801F6038(var_r28, var_r4_2);
    temp_r3_7 = temp_ret_2;
    var_r4_2 = (s32) (u32) (u64) temp_ret_2;
    if ((s32) temp_r3_7 >= 0xC2) {
        goto block_30;
    }
    temp_ret_3 = fn_801F6038(var_r28, var_r4_2);
    temp_r4_2 = (u32) (u64) temp_ret_3;
    if (temp_ret_3 > 0x61) {
        goto block_52;
    }
    fn_801F6038(var_r28, (s32) temp_r4_2);
    fn_800A0DB8((s32) &lbl_6_rodata_738);
    var_r26_2 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7);
    if (var_r31) {
        goto block_41;
    }
    goto block_51;
block_41:
    var_r29 = 0;
    if (var_r31 <= 0) {
        goto block_43;
    }
    var_r0_7 = 1;
    goto block_44;
block_43:
    var_r0_7 = var_r31 >> 0x1F;
block_44:
    var_r4_3 = var_r26_2 + var_r0_7 + 8;
    temp_r3_8 = var_r4_3 >> 0x1FU;
    temp_r0_6 = (var_r4_3 << 0x1D) - temp_r3_8;
    var_r26_2 = ((temp_r0_6 << 3) | (temp_r0_6 >> 0x1DU)) + temp_r3_8;
    goto loop_49;
block_45:
    if (var_r31 <= 0) {
        goto block_47;
    }
    var_r0_8 = 1;
    goto block_48;
block_47:
    var_r0_8 = var_r31 >> 0x1F;
block_48:
    temp_r3_9 = var_r26_2 + var_r0_8 + 8;
    temp_r3_10 = temp_r3_9 >> 0x1FU;
    temp_r0_7 = (temp_r3_9 << 0x1D) - temp_r3_10;
    var_r26_2 = ((temp_r0_7 << 3) | (temp_r0_7 >> 0x1DU)) + temp_r3_10;
loop_49:
    if ((s8) M2C_FIELD((&lbl_8029E460 + var_r26_2), u8 *, 0xBA) == 0) {
        goto block_45;
    }
    temp_ret_4 = fn_801F6038(var_r31, (s32) var_r4_3);
    temp_r3_11 = temp_ret_4;
    var_r4_3 = (u32) (u64) temp_ret_4;
    var_r29 += 1;
    if (var_r29 < (s32) temp_r3_11) {
        goto block_45;
    }
block_51:
    fn_6_A540(var_r26_2, M2C_ERROR(/* Read from unset register $f1 */));
    goto block_68;
block_52:
    fn_801F6038(var_r28, (s32) temp_r4_2);
    fn_800A0DB8((s32) &lbl_6_rodata_738);
    temp_r0_8 = M2C_FIELD(arg0, s32 *, 0x118);
    if (temp_r0_8 <= 0) {
        goto block_54;
    }
    var_r0_9 = 1;
    goto block_55;
block_54:
    var_r0_9 = temp_r0_8 >> 0x1F;
block_55:
    temp_r30 = var_r31 - var_r0_9;
    var_r26_3 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7);
    if (temp_r30 != 0) {
        goto block_57;
    }
    goto block_67;
block_57:
    var_r29_2 = 0;
    if (temp_r30 <= 0) {
        goto block_59;
    }
    var_r0_10 = 1;
    goto block_60;
block_59:
    var_r0_10 = temp_r30 >> 0x1F;
block_60:
    var_r4_4 = var_r26_3 + var_r0_10 + 8;
    temp_r3_12 = var_r4_4 >> 0x1FU;
    temp_r0_9 = (var_r4_4 << 0x1D) - temp_r3_12;
    var_r26_3 = ((temp_r0_9 << 3) | (temp_r0_9 >> 0x1DU)) + temp_r3_12;
    goto loop_65;
block_61:
    if (temp_r30 <= 0) {
        goto block_63;
    }
    var_r0_11 = 1;
    goto block_64;
block_63:
    var_r0_11 = temp_r30 >> 0x1F;
block_64:
    temp_r3_13 = var_r26_3 + var_r0_11 + 8;
    temp_r3_14 = temp_r3_13 >> 0x1FU;
    temp_r0_10 = (temp_r3_13 << 0x1D) - temp_r3_14;
    var_r26_3 = ((temp_r0_10 << 3) | (temp_r0_10 >> 0x1DU)) + temp_r3_14;
loop_65:
    if ((s8) M2C_FIELD((&lbl_8029E460 + var_r26_3), u8 *, 0xBA) == 0) {
        goto block_61;
    }
    temp_ret_5 = fn_801F6038(temp_r30, (s32) var_r4_4);
    temp_r3_15 = temp_ret_5;
    var_r4_4 = (u32) (u64) temp_ret_5;
    var_r29_2 += 1;
    if (var_r29_2 < (s32) temp_r3_15) {
        goto block_61;
    }
block_67:
    fn_6_A540(var_r26_3, M2C_ERROR(/* Read from unset register $f1 */));
block_68:
    var_r26_4 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7);
    if (var_r31 != 0) {
        goto block_70;
    }
    goto block_80;
block_70:
    var_r29_3 = 0;
    if (var_r31 <= 0) {
        goto block_72;
    }
    var_r0_12 = 1;
    goto block_73;
block_72:
    var_r0_12 = var_r31 >> 0x1F;
block_73:
    var_r4_5 = var_r26_4 + var_r0_12 + 8;
    temp_r3_16 = var_r4_5 >> 0x1FU;
    temp_r0_11 = (var_r4_5 << 0x1D) - temp_r3_16;
    var_r26_4 = ((temp_r0_11 << 3) | (temp_r0_11 >> 0x1DU)) + temp_r3_16;
    goto loop_78;
block_74:
    if (var_r31 <= 0) {
        goto block_76;
    }
    var_r0_13 = 1;
    goto block_77;
block_76:
    var_r0_13 = var_r31 >> 0x1F;
block_77:
    temp_r3_17 = var_r26_4 + var_r0_13 + 8;
    temp_r3_18 = temp_r3_17 >> 0x1FU;
    temp_r0_12 = (temp_r3_17 << 0x1D) - temp_r3_18;
    var_r26_4 = ((temp_r0_12 << 3) | (temp_r0_12 >> 0x1DU)) + temp_r3_18;
loop_78:
    if ((s8) M2C_FIELD((&lbl_8029E460 + var_r26_4), u8 *, 0xBA) == 0) {
        goto block_74;
    }
    temp_ret_6 = fn_801F6038(var_r31, (s32) var_r4_5);
    temp_r3_19 = temp_ret_6;
    var_r4_5 = (u32) (u64) temp_ret_6;
    var_r29_3 += 1;
    if (var_r29_3 < (s32) temp_r3_19) {
        goto block_74;
    }
block_80:
    fn_6_AD04(var_r26_4, var_r28, &lbl_6_rodata_510, (f32)(lbl_6_rodata_510) );
    return 1;
}
