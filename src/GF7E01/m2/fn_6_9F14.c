#include "types.h"

extern M2C_UNK fn_6_A540();                     /* extern */
extern M2C_UNK fn_6_AD04();             /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f64 lbl_6_rodata_570;
__declspec(section ".data") extern f32 lbl_6_rodata_738;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_8029E460;

s32 fn_6_9F14(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_8;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r29_3;
    s32 temp_r29_4;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r3;
    s32 temp_r3_5;
    s32 temp_r4_2;
    s8 temp_r26_3;
    s8 temp_r26_4;
    s8 temp_r26_5;
    s8 temp_r26_6;
    s8 temp_r26_7;
    s8 temp_r26_8;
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
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_r4;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u8 temp_r26;
    u8 temp_r26_2;
    s32 phi_r0;
    s32 phi_r0_2;
    u8 phi_r26;
    s32 phi_r4;
    s32 phi_r30;
    u8 phi_r26_2;
    s32 phi_r28;
    s32 phi_r4_2;
    s32 phi_r31;
    s8 phi_r26_3;
    s32 phi_r4_3;
    s32 phi_r29;
    s8 phi_r26_4;
    s32 phi_r0_3;
    s8 phi_r26_5;
    s32 phi_r4_4;
    s32 phi_r29_2;
    s8 phi_r26_6;
    s8 phi_r26_7;
    s32 phi_r4_5;
    s32 phi_r29_3;
    s8 phi_r26_8;
    s32 phi_r0_4;
    s32 phi_r0_5;
    s32 phi_r0_6;
    s32 phi_r0_7;
    s32 phi_r0_8;
    s32 phi_r0_9;
    s32 phi_r0_10;
    s32 phi_r0_11;
    s32 phi_r0_12;
    s32 phi_r0_13;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x104);
    if (temp_r0 == 0) {
        goto block_13;
    }
    if (M2C_FIELD(arg0, f32 *, 0x124) == lbl_6_rodata_514) {
        goto block_8;
    }
    if (temp_r0 <= 0) {
        goto block_4;
    }
    phi_r0 = 1;
    goto block_5;
block_4:
    phi_r0 = temp_r0 >> 0x1F;
block_5:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x110);
    if (temp_r3 == phi_r0) {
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
    phi_r0_2 = 1;
    goto block_11;
block_10:
    phi_r0_2 = temp_r0_2 >> 0x1F;
block_11:
    M2C_FIELD(arg0, s32 *, 0x110) = phi_r0_2;
    M2C_FIELD(arg0, s32 *, 0x114) = 0;
    M2C_FIELD(arg0, s32 *, 0x11C) = (s32) (M2C_FIELD(arg0, s32 *, 0x110) * 0xC2);
block_12:
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_6_rodata_514;
    M2C_FIELD(arg0, s32 *, 0x104) = 0;
    goto block_15;
block_13:
    if ((s32) M2C_FIELD(arg0, u32 *, 0x10C) != 0) {
        goto block_15;
    }
    return 0;
block_15:
    temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x10C) * M2C_FIELD(arg0, s32 *, 0x120);
    if (!(M2C_FIELD(arg0, f32 *, 0x124) >= (f32) temp_r0_3)) {
        goto block_29;
    }
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) temp_r0_3;
    temp_r29 = M2C_FIELD(arg0, s32 *, 0x108);
    phi_r26_2 = (u8) (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7);
    if (temp_r29 != 0) {
        goto block_18;
    }
    goto block_28;
block_18:
    phi_r30 = 0;
    if (temp_r29 <= 0) {
        goto block_20;
    }
    phi_r0_5 = 1;
    goto block_21;
block_20:
    phi_r0_5 = temp_r29 >> 0x1F;
block_21:
    temp_r4 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7) + phi_r0_5 + 8;
    temp_r3_2 = temp_r4 >> 0x1FU;
    temp_r0_4 = (temp_r4 << 0x1D) - temp_r3_2;
    temp_r26 = ((temp_r0_4 << 3) | (temp_r0_4 >> 0x1DU)) + temp_r3_2;
    phi_r26 = temp_r26;
    phi_r4 = (s32) temp_r4;
    phi_r26_2 = temp_r26;
    goto loop_26;
block_22:
    if (temp_r29 <= 0) {
        goto block_24;
    }
    phi_r0_4 = 1;
    goto block_25;
block_24:
    phi_r0_4 = temp_r29 >> 0x1F;
block_25:
    temp_r3_3 = phi_r26 + phi_r0_4 + 8;
    temp_r3_4 = temp_r3_3 >> 0x1FU;
    temp_r0_5 = (temp_r3_3 << 0x1D) - temp_r3_4;
    temp_r26_2 = ((temp_r0_5 << 3) | (temp_r0_5 >> 0x1DU)) + temp_r3_4;
    phi_r26 = temp_r26_2;
    phi_r26_2 = temp_r26_2;
loop_26:
    if ((s8) M2C_FIELD((&lbl_8029E460 + phi_r26), u8 *, 0xBA) == 0) {
        goto block_22;
    }
    temp_ret = fn_801F6038(temp_r29, phi_r4);
    temp_r30 = phi_r30 + 1;
    phi_r4 = (s32) (u32) (u64) temp_ret;
    phi_r30 = temp_r30;
    if (temp_r30 < temp_ret) {
        goto block_22;
    }
block_28:
    M2C_FIELD(&lbl_802995E0, u8 *, 7) = phi_r26_2;
    M2C_FIELD(&lbl_802995E0, u8 *, 6) = phi_r26_2;
    M2C_FIELD(arg0, u32 *, 0x10C) = 0U;
    M2C_FIELD(arg0, s32 *, 0x108) = 0;
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_6_rodata_514;
    return 0;
block_29:
    fn_800A0DB8((s32) &lbl_6_rodata_570);
    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x11C);
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (((f32) temp_r4_2 * M2C_ERROR(/* Read from unset register $f1 */)) + (f32) M2C_FIELD(arg0, s32 *, 0x114));
    phi_r28 = M2C_FIELD(arg0, s32 *, 0x118);
    phi_r4_2 = temp_r4_2 ^ 0x80000000;
    phi_r31 = 0;
    goto loop_37;
block_30:
    temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x118);
    if (temp_r3_5 <= 0) {
        goto block_32;
    }
    phi_r0_7 = 1;
    goto block_33;
block_32:
    phi_r0_7 = temp_r3_5 >> 0x1F;
block_33:
    phi_r31 -= phi_r0_7;
    if (temp_r3_5 <= 0) {
        goto block_35;
    }
    phi_r0_6 = 1;
    goto block_36;
block_35:
    phi_r0_6 = temp_r3_5 >> 0x1F;
block_36:
    phi_r28 -= phi_r0_6 * 0xC2;
loop_37:
    /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_801F6038(phi_r28, phi_r4_2);
    temp_r4_3 = (u32) (u64) temp_ret_2;
    phi_r4_2 = (s32) temp_r4_3;
    if (temp_ret_2 >= 0xC2) {
        goto block_30;
    }
    temp_ret_3 = fn_801F6038(phi_r28, (s32) temp_r4_3);
    temp_r4_4 = (u32) (u64) temp_ret_3;
    if (temp_ret_3 > 0x61) {
        goto block_52;
    }
    fn_801F6038(phi_r28, (s32) temp_r4_4);
    fn_800A0DB8((s32) &lbl_6_rodata_738);
    phi_r26_4 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7);
    if (phi_r31 != 0) {
        goto block_41;
    }
    goto block_51;
block_41:
    phi_r29 = 0;
    if (phi_r31 <= 0) {
        goto block_43;
    }
    phi_r0_9 = 1;
    goto block_44;
block_43:
    phi_r0_9 = phi_r31 >> 0x1F;
block_44:
    temp_r4_5 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7) + phi_r0_9 + 8;
    temp_r3_6 = temp_r4_5 >> 0x1FU;
    temp_r0_6 = (temp_r4_5 << 0x1D) - temp_r3_6;
    temp_r26_3 = ((temp_r0_6 << 3) | (temp_r0_6 >> 0x1DU)) + temp_r3_6;
    phi_r26_3 = temp_r26_3;
    phi_r4_3 = (s32) temp_r4_5;
    phi_r26_4 = temp_r26_3;
    goto loop_49;
block_45:
    if (phi_r31 <= 0) {
        goto block_47;
    }
    phi_r0_8 = 1;
    goto block_48;
block_47:
    phi_r0_8 = phi_r31 >> 0x1F;
block_48:
    temp_r3_7 = phi_r26_3 + phi_r0_8 + 8;
    temp_r3_8 = temp_r3_7 >> 0x1FU;
    temp_r0_7 = (temp_r3_7 << 0x1D) - temp_r3_8;
    temp_r26_4 = ((temp_r0_7 >> 0x1DU) | (temp_r0_7 << 3)) + temp_r3_8;
    phi_r26_3 = temp_r26_4;
    phi_r26_4 = temp_r26_4;
loop_49:
    if ((s8) M2C_FIELD((&lbl_8029E460 + phi_r26_3), u8 *, 0xBA) == 0) {
        goto block_45;
    }
    temp_ret_4 = fn_801F6038(phi_r31, phi_r4_3);
    temp_r29_2 = phi_r29 + 1;
    phi_r4_3 = (s32) (u32) (u64) temp_ret_4;
    phi_r29 = temp_r29_2;
    if (temp_r29_2 < temp_ret_4) {
        goto block_45;
    }
block_51:
    fn_6_A540(phi_r26_4);
    goto block_68;
block_52:
    fn_801F6038(phi_r28, (s32) temp_r4_4);
    fn_800A0DB8((s32) &lbl_6_rodata_738);
    temp_r0_8 = M2C_FIELD(arg0, s32 *, 0x118);
    if (temp_r0_8 <= 0) {
        goto block_54;
    }
    phi_r0_3 = 1;
    goto block_55;
block_54:
    phi_r0_3 = temp_r0_8 >> 0x1F;
block_55:
    temp_r30_2 = phi_r31 - phi_r0_3;
    phi_r26_6 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7);
    if (temp_r30_2 != 0) {
        goto block_57;
    }
    goto block_67;
block_57:
    phi_r29_2 = 0;
    if (temp_r30_2 <= 0) {
        goto block_59;
    }
    phi_r0_11 = 1;
    goto block_60;
block_59:
    phi_r0_11 = temp_r30_2 >> 0x1F;
block_60:
    temp_r4_6 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7) + phi_r0_11 + 8;
    temp_r3_9 = temp_r4_6 >> 0x1FU;
    temp_r0_9 = (temp_r4_6 << 0x1D) - temp_r3_9;
    temp_r26_5 = ((temp_r0_9 << 3) | (temp_r0_9 >> 0x1DU)) + temp_r3_9;
    phi_r26_5 = temp_r26_5;
    phi_r4_4 = (s32) temp_r4_6;
    phi_r26_6 = temp_r26_5;
    goto loop_65;
block_61:
    if (temp_r30_2 <= 0) {
        goto block_63;
    }
    phi_r0_10 = 1;
    goto block_64;
block_63:
    phi_r0_10 = temp_r30_2 >> 0x1F;
block_64:
    temp_r3_10 = phi_r26_5 + phi_r0_10 + 8;
    temp_r3_11 = temp_r3_10 >> 0x1FU;
    temp_r0_10 = (temp_r3_10 << 0x1D) - temp_r3_11;
    temp_r26_6 = ((temp_r0_10 << 3) | (temp_r0_10 >> 0x1DU)) + temp_r3_11;
    phi_r26_5 = temp_r26_6;
    phi_r26_6 = temp_r26_6;
loop_65:
    if ((s8) M2C_FIELD((&lbl_8029E460 + phi_r26_5), u8 *, 0xBA) == 0) {
        goto block_61;
    }
    temp_ret_5 = fn_801F6038(temp_r30_2, phi_r4_4);
    temp_r29_3 = phi_r29_2 + 1;
    phi_r4_4 = (s32) (u32) (u64) temp_ret_5;
    phi_r29_2 = temp_r29_3;
    if (temp_r29_3 < temp_ret_5) {
        goto block_61;
    }
block_67:
    fn_6_A540(phi_r26_6);
block_68:
    phi_r26_8 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7);
    if (phi_r31 != 0) {
        goto block_70;
    }
    goto block_80;
block_70:
    phi_r29_3 = 0;
    if (phi_r31 <= 0) {
        goto block_72;
    }
    phi_r0_13 = 1;
    goto block_73;
block_72:
    phi_r0_13 = phi_r31 >> 0x1F;
block_73:
    temp_r4_7 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 7) + phi_r0_13 + 8;
    temp_r3_12 = temp_r4_7 >> 0x1FU;
    temp_r0_11 = (temp_r4_7 << 0x1D) - temp_r3_12;
    temp_r26_7 = ((temp_r0_11 << 3) | (temp_r0_11 >> 0x1DU)) + temp_r3_12;
    phi_r26_7 = temp_r26_7;
    phi_r4_5 = (s32) temp_r4_7;
    phi_r26_8 = temp_r26_7;
    goto loop_78;
block_74:
    if (phi_r31 <= 0) {
        goto block_76;
    }
    phi_r0_12 = 1;
    goto block_77;
block_76:
    phi_r0_12 = phi_r31 >> 0x1F;
block_77:
    temp_r3_13 = phi_r26_7 + phi_r0_12 + 8;
    temp_r3_14 = temp_r3_13 >> 0x1FU;
    temp_r0_12 = (temp_r3_13 << 0x1D) - temp_r3_14;
    temp_r26_8 = ((temp_r0_12 << 3) | (temp_r0_12 >> 0x1DU)) + temp_r3_14;
    phi_r26_7 = temp_r26_8;
    phi_r26_8 = temp_r26_8;
loop_78:
    if ((s8) M2C_FIELD((&lbl_8029E460 + phi_r26_7), u8 *, 0xBA) == 0) {
        goto block_74;
    }
    temp_ret_6 = fn_801F6038(phi_r31, phi_r4_5);
    temp_r29_4 = phi_r29_3 + 1;
    phi_r4_5 = (s32) (u32) (u64) temp_ret_6;
    phi_r29_3 = temp_r29_4;
    if (temp_r29_4 < temp_ret_6) {
        goto block_74;
    }
block_80:
    fn_6_AD04(phi_r26_8, phi_r28, &lbl_6_rodata_510, lbl_6_rodata_510);
    return 1;
}