#include "types.h"

extern s32 fn_800FAF2C(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025B960;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802D7DF8;
__declspec(section ".data") extern M2C_UNK lbl_802D7E70;
extern s32 lbl_80385B14;
extern f32 lbl_803862F8;
extern const f32 lbl_803862FC;
extern s16 lbl_80386318;
extern u8 *lbl_8038631C;
extern const f32 lbl_80386320;
extern const f32 lbl_80389D50;
extern const f32 lbl_80389D5C;
extern const f32 lbl_80389D60;
extern const f32 lbl_80389D64;
extern const f32 lbl_80389D68;
extern const f32 lbl_80389D70;
extern const f32 lbl_80389D74;
extern const f32 lbl_80389D78;
extern const f32 lbl_80389D80;

u32 fn_800FCEB0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp18;
    f32 sp10;
    f32 spC;
    f32 sp14;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_ret;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r27;
    s32 temp_r8;
    s32 temp_ret_2;
    s32 var_r20;
    u16 temp_r0_3;
    u16 temp_r3;
    u32 temp_r19;
    u32 temp_r4;
    u32 var_r3;
    u8 *temp_r23;
    u8 *temp_r21;
    void *temp_r21_2;
    void *temp_r24;
    u8 *var_r25;
    u8 *var_r26;

    var_r3 = arg0;
    temp_r21 = (u8 *)&lbl_802D7E70 + 0x1660;
    temp_r0 = lbl_80385B14 * 0x38;
    temp_r19 = var_r3;
    var_r26 = (u8 *)&lbl_802D7E70 + 0x1740;
    var_r25 = (u8 *)&lbl_802D7E70 + 0x260;
    temp_r21_2 = temp_r21 + temp_r0;
    temp_r27 = lbl_80385B14 * 4;
    temp_r24 = temp_r21 + temp_r0;
    temp_r23 = (u8 *)&lbl_802A2B60 + (lbl_80385B14 * 0x48) + 0x13;
    var_r20 = 0;
    goto loop_107;
block_1:
    if ((s8) M2C_FIELD(var_r25, u8 *, 0x1C) != 0) {
        goto block_106;
    }
    temp_r0_2 = M2C_FIELD(var_r25, s32 *, 0x18);
    if ((s32) temp_r19 != temp_r0_2) {
        goto block_106;
    }
    if (!(temp_r0_2 == 6)) {
        return var_r3;
    }
        goto block_6;
        }
        if (temp_r0_2 == 4) {
        goto block_6;
        }
        if (temp_r0_2 != 5) {
        goto block_7;
        }
        block_6:
        temp_ret = fn_8015F068(M2C_FIELD(var_r25, s32 *, 0x24));
        var_r3 = (*( u32 *)(void *)&(temp_ret));
        M2C_FIELD(var_r26, f32 *, 0x3C) = (f32) ((lbl_80389D64 * (lbl_80389D5C + temp_ret)) + lbl_80389D60);
        goto block_8;
        block_7:
        M2C_FIELD(var_r26, f32 *, 0x3C) = (f32) lbl_80389D5C;
        block_8:
        temp_r0_3 = M2C_FIELD(temp_r21_2, u16 *, 0x18);
        if (temp_r0_3 != 1) {
        goto block_77;
        }
        temp_f2 = M2C_FIELD(var_r25, f32 *, 0xC);
        temp_f1 = M2C_FIELD(var_r25, f32 *, 0x10);
        sp10 = temp_f2;
        sp14 = temp_f1;
        sp18 = lbl_80389D50;
        if (lbl_80389D50 != temp_f2) {
        goto block_11;
        }
        if (lbl_80389D50 == temp_f1) {
        goto block_106;
        }
        block_11:
        temp_r3 = fn_8015F1BC(sp14, temp_f2, ((s32)0));
        temp_f29 = fn_8015EFD0((s32) temp_r3);
        temp_f1_2 = fn_8015F068((s32) temp_r3);
        if ((s32) temp_r3 != 0) {
        goto block_19;
        }
        if (lbl_80389D50 != temp_f1_2) {
        goto block_14;
        }
        sp14 = lbl_80389D50;
        sp10 = lbl_80389D5C;
        goto block_50;
        block_14:
        if (lbl_80389D5C != temp_f1_2) {
        goto block_16;
        }
        sp10 = lbl_80389D50;
        *((s32 *) &sp14) = lbl_80389D5C;
        goto block_50;
        block_16:
        if (lbl_80389D68 != temp_f1_2) {
        goto block_18;
        }
        sp10 = lbl_80389D50;
        sp14 = lbl_80389D68;
        goto block_50;
        block_18:
        OSReport(temp_f1_2, lbl_80389D50, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        goto block_50;
        block_19:
        if ((s32) temp_r3 <= 0) {
        goto block_22;
        }
        if ((s32) temp_r3 > 0x2000) {
        goto block_22;
        }
        sp10 = lbl_80389D5C;
        sp14 = temp_f1_2 / temp_f29;
        goto block_50;
        block_22:
        if ((s32) temp_r3 <= 0x2000) {
        goto block_25;
        }
        if ((s32) temp_r3 >= 0x4000) {
        goto block_25;
        }
        sp14 = lbl_80389D5C;
        sp10 = temp_f29 / temp_f1_2;
        goto block_50;
        block_25:
        if ((s32) temp_r3 != 0x4000) {
        goto block_27;
        }
        sp10 = lbl_80389D50;
        sp14 = lbl_80389D5C;
        goto block_50;
        block_27:
        if ((s32) temp_r3 <= 0x4000) {
        goto block_30;
        }
        if ((s32) temp_r3 > 0x6000) {
        goto block_30;
        }
        sp14 = lbl_80389D5C;
        sp10 = temp_f29 / temp_f1_2;
        goto block_50;
        block_30:
        if ((s32) temp_r3 <= 0x6000) {
        goto block_33;
        }
        if ((s32) temp_r3 >= 0x8000) {
        goto block_33;
        }
        sp10 = lbl_80389D68;
        sp14 = -(temp_f1_2 / temp_f29);
        goto block_50;
        block_33:
        if (temp_r3 != -0x8000U) {
        goto block_35;
        }
        sp10 = lbl_80389D68;
        sp14 = lbl_80389D50;
        goto block_50;
        block_35:
        if ((s32) temp_r3 <= 0x8000) {
        goto block_38;
        }
        if ((s32) temp_r3 > 0xA000) {
        goto block_38;
        }
        sp10 = lbl_80389D68;
        sp14 = -(temp_f1_2 / temp_f29);
        goto block_50;
        block_38:
        if ((s32) temp_r3 <= 0xA000) {
        goto block_41;
        }
        if ((s32) temp_r3 >= 0xC000) {
        goto block_41;
        }
        sp10 = -(temp_f29 / temp_f1_2);
        sp14 = lbl_80389D68;
        goto block_50;
        block_41:
        if (temp_r3 != -0x4000U) {
        goto block_43;
        }
        sp10 = lbl_80389D50;
        *((s32 *) &sp14) = lbl_80389D68;
        goto block_50;
        block_43:
        if ((s32) temp_r3 <= 0xC000) {
        goto block_46;
        }
        if ((s32) temp_r3 > 0xE000) {
        goto block_46;
        }
        sp14 = lbl_80389D68;
        sp10 = -(temp_f29 / temp_f1_2);
        goto block_50;
        block_46:
        if ((s32) temp_r3 <= 0xE000) {
        goto block_49;
        }
        if ((s32) temp_r3 >= 0x10000) {
        goto block_49;
        }
        sp10 = lbl_80389D5C;
        sp14 = temp_f1_2 / temp_f29;
        goto block_50;
        block_49:
        OSReport(sp10, sp14, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        block_50:
        fn_8015E8DC(&sp10, &sp10, ((s32)0));
        fn_8015E8DC(&sp10, &sp10, ((s32)0));
        temp_r8 = temp_r3 + 0x4000;
        temp_f4 = sp10 + lbl_803862F8;
        temp_f2_2 = (sp14 * *((u8 *)&temp_r27 + lbl_802D7DF8)) + lbl_803862FC;
        M2C_FIELD(var_r26, f32 *, 0) = temp_f4;
        M2C_FIELD(var_r26, f32 *, 4) = temp_f2_2;
        M2C_FIELD(var_r26, f32 *, 8) = (f32) lbl_80389D70;
        M2C_FIELD(var_r26, s32 *, 0x28) = temp_r8;
        M2C_FIELD(var_r26, f32 *, 0x30) = (f32) lbl_80389D5C;
        M2C_FIELD(var_r26, f32 *, 0x34) = (f32) lbl_80389D5C;
        M2C_FIELD(var_r26, f32 *, 0x38) = (f32) lbl_80389D5C;
        M2C_FIELD(var_r26, f32 *, 0x3C) = (f32) lbl_80389D5C;
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) *((u8 *)&lbl_8025B960 + (M2C_FIELD(var_r25, s32 *, 0x18) * 4));
        M2C_FIELD(var_r26, f32 *, 0x20) = farg0;
        M2C_FIELD(var_r26, f32 *, 0x24) = farg1;
        sp8 = lbl_80389D5C;
        spC = lbl_80389D5C;
        temp_ret_2 = fn_800FAF2C(var_r26, var_r26 + 4, &spC, &sp8, &lbl_8025B960, temp_r8, lbl_80389D70, temp_f2_2, sp14, temp_f4);
        var_r3 = temp_ret_2;
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * spC);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * sp8);
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * lbl_80386320);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * lbl_80386320);
        if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) {
        goto block_63;
        }
        if ((s32) temp_r19 != 7) {
        goto block_54;
        }
        if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) != 0) {
        goto block_54;
        }
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x68);
        goto block_63;
        block_54:
        if ((s32) temp_r19 != 8) {
        goto block_57;
        }
        if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) != 1) {
        goto block_57;
        }
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x6C);
        goto block_63;
        block_57:
        if ((s32) temp_r19 != 9) {
        goto block_60;
        }
        if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) != 2) {
        goto block_60;
        }
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x70);
        goto block_63;
        block_60:
        if ((s32) temp_r19 != 0xA) {
        goto block_63;
        }
        if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) != 3) {
        goto block_63;
        }
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x74);
        block_63:
        temp_r0_4 = M2C_FIELD(var_r25, s32 *, 0x18);
        if (temp_r0_4 == 0) {
        goto block_106;
        }
        if (temp_r0_4 == 2) {
        goto block_106;
        }
        temp_r22 = (s8) *temp_r23 == 1;
        ((s32)0);
        if (fn_800FB900((s32) var_r3, (s32) (u32) (u64) temp_ret_2) != M2C_FIELD(lbl_8038631C + ((temp_r22 * 4) + 0x4C), M2C_UNK *, 0)) {
        goto block_76;
        }
        temp_r0_5 = M2C_FIELD(var_r25, s32 *, 0x18);
        if (temp_r0_5 >= 0x15) {
        goto block_69;
        }
        if (temp_r0_5 == 1) {
        goto block_71;
        }
        goto block_73;
        block_69:
        if (temp_r0_5 >= 0x19) {
        goto block_73;
        }
        goto block_76;
        block_71:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x14) {
        goto block_76;
        }
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * lbl_80389D74);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * lbl_80389D74);
        goto block_76;
        block_73:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_75;
        }
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * lbl_80389D78);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * lbl_80389D78);
        goto block_76;
        block_75:
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * lbl_80389D74);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * lbl_80389D74);
        block_76:
        var_r3 = fn_8016F89C((u32) var_r26);
        goto block_106;
        block_77:
        if (temp_r0_3 != 3) {
        goto block_106;
        }
        temp_f2_3 = M2C_FIELD(var_r25, f32 *, 0xC);
        temp_f1_3 = M2C_FIELD(var_r25, f32 *, 0x10);
        sp10 = temp_f2_3;
        sp14 = temp_f1_3;
        sp18 = lbl_80389D50;
        if (lbl_80389D50 != temp_f2_3) {
        goto block_80;
        }
        if (lbl_80389D50 == temp_f1_3) {
        goto block_106;
        }
        block_80:
        if ((s8) M2C_FIELD(var_r25, u8 *, 0x1C) != 0) {
        goto block_106;
        }
        fn_8015E904(&sp10, &sp10);
        fn_8015E8DC(&sp10, &sp10, ((s32)0));
        fn_8015E8DC(&sp10, &sp10, ((s32)0));
        temp_f3 = (sp14 * *((u8 *)&lbl_802D7DF8 + temp_r27)) + lbl_803862FC;
        M2C_FIELD(var_r26, f32 *, 0) = (f32) (sp10 + lbl_803862F8);
        M2C_FIELD(var_r26, f32 *, 4) = temp_f3;
        M2C_FIELD(var_r26, f32 *, 8) = (f32) lbl_80389D70;
        M2C_FIELD(var_r26, s32 *, 0x28) = (s32) (fn_8015F1BC(sp14, sp10, temp_f3) + 0x4000);
        sp8 = lbl_80389D5C;
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) *((u8 *)&lbl_8025B960 + (M2C_FIELD(var_r25, s32 *, 0x18) * 4));
        M2C_FIELD(var_r26, f32 *, 0x30) = (f32) lbl_80389D5C;
        M2C_FIELD(var_r26, f32 *, 0x34) = (f32) lbl_80389D5C;
        M2C_FIELD(var_r26, f32 *, 0x38) = (f32) lbl_80389D5C;
        M2C_FIELD(var_r26, f32 *, 0x3C) = (f32) lbl_80389D5C;
        M2C_FIELD(var_r26, f32 *, 0x20) = farg0;
        M2C_FIELD(var_r26, f32 *, 0x24) = farg1;
        spC = lbl_80389D5C;
        temp_r4 = (u32) (u64) fn_800FAF2C(var_r26, var_r26 + 4, &spC, &sp8);
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * spC);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * sp8);
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * lbl_80389D80);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * lbl_80389D80);
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * lbl_80386320);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * lbl_80386320);
        M2C_FIELD(var_r26, s32 *, 0x2C) = 5;
        if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) {
        goto block_94;
        }
        if ((s32) temp_r19 != 7) {
        goto block_85;
        }
        if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) != 0) {
        goto block_85;
        }
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x68);
        goto block_94;
        block_85:
        if ((s32) temp_r19 != 8) {
        goto block_88;
        }
        if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) != 1) {
        goto block_88;
        }
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x6C);
        goto block_94;
        block_88:
        if ((s32) temp_r19 != 9) {
        goto block_91;
        }
        if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) != 2) {
        goto block_91;
        }
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x70);
        goto block_94;
        block_91:
        if ((s32) temp_r19 != 0xA) {
        goto block_94;
        }
        if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) != 3) {
        goto block_94;
        }
        M2C_FIELD(var_r26, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x74);
        block_94:
        temp_r22_2 = (s8) *temp_r23 == 1;
        ((s32)0);
        if (fn_800FB900(5, (s32) temp_r4) != M2C_FIELD(lbl_8038631C + ((temp_r22_2 * 4) + 0x4C), M2C_UNK *, 0)) {
        goto block_105;
        }
        temp_r0_6 = M2C_FIELD(var_r25, s32 *, 0x18);
        if (temp_r0_6 >= 0x15) {
        goto block_98;
        }
        if (temp_r0_6 == 1) {
        goto block_100;
        }
        goto block_102;
        block_98:
        if (temp_r0_6 >= 0x19) {
        goto block_102;
        }
        goto block_105;
        block_100:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x14) {
        goto block_105;
        }
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * lbl_80389D74);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * lbl_80389D74);
        goto block_105;
        block_102:
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_104;
        }
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * lbl_80389D78);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * lbl_80389D78);
        goto block_105;
        block_104:
        M2C_FIELD(var_r26, f32 *, 0x20) = (f32) (M2C_FIELD(var_r26, f32 *, 0x20) * lbl_80389D74);
        M2C_FIELD(var_r26, f32 *, 0x24) = (f32) (M2C_FIELD(var_r26, f32 *, 0x24) * lbl_80389D74);
        block_105:
        var_r3 = fn_8016F89C((u32) var_r26);
        block_106:
        var_r26 += 0x60;
        var_r25 += 0x28;
        var_r20 += 1;
        loop_107:
        if (var_r20 < (s16) lbl_80386318) {
        goto block_1;
}
