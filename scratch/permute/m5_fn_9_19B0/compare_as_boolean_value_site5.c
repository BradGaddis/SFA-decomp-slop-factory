#include "types.h"

extern s32 fn_8_40D0();                        /* extern */
extern M2C_UNK fn_8_4144();      /* extern */
extern M2C_UNK fn_8_4174();           /* extern */
extern M2C_UNK fn_8_4DDC();                             /* extern */
extern M2C_UNK fn_8_4E04();                                /* extern */
extern s32 fn_8_7CC0();                                    /* extern */
s32 *fn_9_170(void *);                              /* extern */
extern M2C_UNK lbl_8029A8B0;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D0C;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B00;
extern s8 lbl_80386148;
__declspec(section ".data") extern s32 lbl_9_bss_274;
__declspec(section ".data") extern s32 lbl_9_bss_2E8;
__declspec(section ".data") extern f64 lbl_9_rodata_128;
__declspec(section ".data") extern f32 lbl_9_rodata_160;
__declspec(section ".data") extern f32 lbl_9_rodata_170;
__declspec(section ".data") extern f32 lbl_9_rodata_CC;
__declspec(section ".data") extern f32 lbl_9_rodata_D0;

void fn_9_19B0(void *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r3;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_8;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r30;
    s32 var_r31;
    u32 temp_r31;
    u32 temp_r3_9;
    u32 temp_r5_2;
    u32 temp_r5_4;
    u32 temp_r5_5;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r5_3;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_9;
    }
    if (temp_r0 >= 1) {
        goto block_4;
    }
    if (temp_r0 >= 0) {
        goto block_6;
    }
    goto block_27;
block_4:
    if (temp_r0 >= 3) {
        goto block_27;
    }
    goto block_26;
block_6:
    if (fn_8001AF34() != 0) {
        goto block_126;
    }
    M2C_FIELD(arg0, s32 **, 0x38) = fn_9_170(arg0);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_9:
    if ((u32) (*M2C_FIELD(arg0, s32 **, 0x38) + 0x10000) != 0xFFFF) {
        goto block_126;
    }
    lbl_80386148 = 0;
    lbl_80385AF4 = 0x1E;
    if ((u32) M2C_FIELD(arg0, u32 *, 0xBC) == 0U) {
        goto block_12;
    }
    fn_8_4E04();
block_12:
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 4) == 0) {
        goto block_24;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) >= 5) {
        goto block_18;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) == 0) {
        goto block_22;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) < 0) {
        goto block_23;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) >= 3) {
        goto block_22;
    }
    goto block_23;
block_18:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) == 8) {
        goto block_23;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) >= 8) {
        goto block_23;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) >= 7) {
        goto block_22;
    }
    goto block_23;
block_22:
    fn_800A0E4C(8U, 1U);
    goto block_24;
block_23:
    fn_800A0E4C(7U, 1U);
block_24:
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_26:
    fn_800AC958(fn_800C3A04(arg0));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_27:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x160) == 0) {
        goto block_29;
    }
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + lbl_80385B00);
    goto block_31;
block_29:
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x110) != lbl_9_rodata_170) {
        goto block_31;
    }
    M2C_FIELD(arg0, s32 *, 0x160) = 1;
block_31:
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + lbl_80385B00);
    if ((u32) M2C_FIELD(arg0, u32 *, 0xBC) == 0U) {
        goto block_43;
    }
    temp_r3 = fn_8_7CC0();
    if (temp_r3 <= (s32) lbl_9_bss_2E8) {
        goto block_34;
    }
    lbl_9_bss_2E8 = temp_r3;
block_34:
    M2C_FIELD(arg0, s32 *, 0xE8) = fn_8_40D0(M2C_FIELD(arg0, u32 *, 0xBC), 0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xE8) < (s32) (M2C_FIELD((M2C_FIELD(arg0, u8 **, 0x190) + (lbl_9_bss_274 * 0x10)), s16 *, 2) - 1)) {
        goto block_36;
    }
    fn_8_4144(M2C_FIELD(arg0, u32 *, 0xBC), 0, 0);
    fn_8_4174(M2C_FIELD(arg0, u32 *, 0xBC), 0, 0);
    M2C_FIELD(arg0, s32 *, 0xFC) = 1;
block_36:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x148) != 0) {
        goto block_43;
    }
    var_r30 = 0;
    var_r31 = 0;
loop_38:
    temp_r3_2 = M2C_FIELD(arg0, u8 **, 0x190) + var_r31;
    if ((s8) M2C_FIELD(temp_r3_2, u8 *, 6) != 0) {
        goto block_42;
    }
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x110) != (f32) M2C_FIELD(temp_r3_2, s16 *, 4)) {
        goto block_42;
    }
    lbl_9_bss_274 = var_r30;
    fn_8_4144(M2C_FIELD(arg0, u32 *, 0xBC), 0, *(M2C_FIELD(arg0, u8 **, 0x190) + var_r31) - 1, 0);
    fn_8_4174(M2C_FIELD(arg0, u32 *, 0xBC), 0, 0);
    M2C_FIELD(arg0, s32 *, 0xE8) = (s32) (*(M2C_FIELD(arg0, u8 **, 0x190) + (lbl_9_bss_274 * 0x10)) - 1);
    *(M2C_FIELD(arg0, u8 **, 0x190) + ((lbl_9_bss_274 * 0x10) + 6)) = 1;
    M2C_FIELD(arg0, s32 *, 0xFC) = 0;
    if (var_r30 != 0) {
        goto block_42;
    }
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) lbl_9_rodata_CC;
block_42:
    var_r30 += 1;
    var_r31 += 0x10;
    if (var_r30 < 8) {
        goto loop_38;
    }
block_43:
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x148);
    if (temp_r4 == 0) {
        goto block_46;
    }
    fn_800A0E08(0x5A);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xFC) == 0) {
        goto block_123;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_46:
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x1000)) {
        goto block_48;
    }
    fn_800C3AF8(M2C_FIELD(arg0, s32 *, 0x40));
    M2C_FIELD(arg0, s32 *, 0x148) = 1;
    lbl_9_bss_274 = 7;
    fn_8_4144(M2C_FIELD(arg0, u32 *, 0xBC), 0, M2C_FIELD(M2C_FIELD(arg0, void **, 0x190), s16 *, 0x70) - 1, 0);
    fn_8_4174(M2C_FIELD(arg0, u32 *, 0xBC), 0, 0);
    M2C_FIELD(arg0, s32 *, 0xE8) = (s32) (*(M2C_FIELD(arg0, u8 **, 0x190) + (lbl_9_bss_274 * 0x10)) - 1);
    M2C_FIELD((M2C_FIELD(arg0, u8 **, 0x190) + (lbl_9_bss_274 * 0x10)), s8 *, 6) = 1;
    M2C_FIELD(arg0, s32 *, 0xFC) = 0;
    goto block_78;
block_48:
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
        goto block_64;
    }
    if ((s32) lbl_9_bss_274 != 0) {
        goto block_51;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xFC) == 0) {
        goto block_64;
    }
block_51:
    fn_800C3AF8(M2C_FIELD(arg0, s32 *, 0x40));
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) + 1);
    goto loop_54;
block_52:
    if ((u16) temp_r0_2 == 2) {
        goto block_55;
    }
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) + 1);
loop_54:
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x118);
    temp_r0_2 = (int) (*(M2C_FIELD(arg0, u8 ***, 0x1C0) + ((temp_r5 * 0x4C) + 0x20)));
    if ((u16) temp_r0_2 != 0) {
        goto block_52;
    }
block_55:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x148) != 0) {
        goto block_78;
    }
    M2C_FIELD(arg0, s32 *, 0x11C) = temp_r5;
    temp_r3_3 = (void *) (M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C));
    if ((u16) M2C_FIELD(temp_r3_3, s32 *, 0x20) != 2) {
        goto block_58;
    }
    M2C_FIELD(arg0, u32 *, 0x150) = (u32) M2C_FIELD(temp_r3_3, u32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(arg0, s32 *, 0x150);
    M2C_FIELD(arg0, s32 *, 0x128) = -1;
    M2C_FIELD(arg0, s32 *, 0x12C) = -1;
    M2C_FIELD(arg0, s32 *, 0x14C) = 0;
    M2C_FIELD(arg0, s32 *, 0x140) = 1;
    M2C_FIELD(arg0, s32 *, 0x130) = 2;
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) - 1);
    goto block_78;
block_58:
    M2C_FIELD(arg0, s32 *, 0x128) = (s32) M2C_FIELD(temp_r3_3, s32 *, 0x30);
    M2C_FIELD(arg0, s32 *, 0x12C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x34);
    temp_r3_4 = (void *) (M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C));
    M2C_FIELD(arg0, s32 *, 0x14C) = (s32) (M2C_FIELD(temp_r3_4, s32 *, 0x70) - M2C_FIELD(temp_r3_4, s32 *, 0x24));
    M2C_FIELD(arg0, s32 *, 0x11C) = (s32) (M2C_FIELD(arg0, s32 *, 0x11C) + 1);
    M2C_FIELD(arg0, s32 *, 0x140) = 1;
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x128);
    if (temp_r6 != -1) {
        goto block_60;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x12C) == -1) {
        goto block_78;
    }
block_60:
    if (temp_r6 != (s32) M2C_FIELD(arg0, s32 *, 0x120)) {
        goto block_63;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x12C) != (s32) M2C_FIELD(arg0, s32 *, 0x124)) {
        goto block_63;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), u32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) - 1);
    M2C_FIELD(arg0, u32 *, 0x150) = fn_801EFB1C(M2C_FIELD(arg0, f32 *, 0x110), ((s32)0));
    M2C_FIELD(arg0, s32 *, 0x130) = 0;
    goto block_78;
block_63:
    M2C_FIELD(arg0, s32 *, 0x120) = temp_r6;
    M2C_FIELD(arg0, s32 *, 0x124) = (s32) M2C_FIELD(arg0, s32 *, 0x12C);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), u32 *, 0x24) + (f32) M2C_FIELD(arg0, u32 *, 0x154));
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(arg0, u32 *, 0x154);
    M2C_FIELD(arg0, u32 *, 0x150) = fn_801EFB1C(M2C_FIELD(arg0, f32 *, 0x110) - (f32) M2C_FIELD(arg0, u32 *, 0x154), (f32) lbl_9_rodata_128);
    M2C_FIELD(arg0, s32 *, 0x138) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x48);
    M2C_FIELD(arg0, s32 *, 0x130) = 4;
    goto block_78;
block_64:
    if (temp_r4 != 0) {
        goto block_78;
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x110);
    temp_r3_5 = (void *) (M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x11C) * 0x4C));
    temp_r5_2 = M2C_FIELD(temp_r3_5, u32 *, 0x24);
    ((s32)0);
    if (temp_f1 != (f32) temp_r5_2) {
        goto block_71;
    }
    if ((u16) M2C_FIELD(temp_r3_5, s32 *, 0x20) == 2) {
        goto block_78;
    }
    M2C_FIELD(arg0, s32 *, 0x140) = 1;
    M2C_FIELD(arg0, s32 *, 0x128) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x11C) * 0x4C)), s32 *, 0x30);
    M2C_FIELD(arg0, s32 *, 0x12C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x11C) * 0x4C)), s32 *, 0x34);
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x11C);
    if (temp_r0_3 != 0) {
        goto block_69;
    }
    M2C_FIELD(arg0, s32 *, 0x118) = temp_r0_3;
    temp_r4_2 = (void *) (M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C));
    M2C_FIELD(arg0, s32 *, 0x14C) = (s32) (M2C_FIELD(temp_r4_2, s32 *, 0x70) - M2C_FIELD(temp_r4_2, s32 *, 0x24));
    M2C_FIELD(arg0, s32 *, 0x120) = (s32) M2C_FIELD(arg0, s32 *, 0x128);
    M2C_FIELD(arg0, s32 *, 0x124) = (s32) M2C_FIELD(arg0, s32 *, 0x12C);
    M2C_FIELD(arg0, u32 *, 0x150) = fn_801EFB1C(M2C_FIELD(arg0, f32 *, 0x110) - (f32) (M2C_FIELD(arg0, u32 *, 0x154) * 2), (f32) lbl_9_rodata_128);
    M2C_FIELD(arg0, s32 *, 0x130) = 4;
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_9_rodata_CC;
    M2C_FIELD(arg0, s32 *, 0x138) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x48);
    goto block_70;
block_69:
    M2C_FIELD(arg0, u32 *, 0x150) = fn_801EFB1C(M2C_FIELD(arg0, f32 *, 0x110), (f32) lbl_9_rodata_128);
    M2C_FIELD(arg0, s32 *, 0x130) = 0;
block_70:
    M2C_FIELD(arg0, s32 *, 0x11C) = (s32) (M2C_FIELD(arg0, s32 *, 0x11C) + 1);
    goto block_78;
block_71:
    ((s32)0);
    if (temp_f1 != (f32) (temp_r5_2 - 0x14)) {
        goto block_78;
    }
    M2C_FIELD(arg0, s32 *, 0x128) = (s32) M2C_FIELD(temp_r3_5, s32 *, 0x30);
    M2C_FIELD(arg0, s32 *, 0x12C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x11C) * 0x4C)), s32 *, 0x34);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x128) != (s32) M2C_FIELD(arg0, s32 *, 0x120)) {
        goto block_74;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x12C) == (s32) M2C_FIELD(arg0, s32 *, 0x124)) {
        goto block_78;
    }
block_74:
    M2C_FIELD(arg0, s32 *, 0x140) = 1;
    M2C_FIELD(arg0, u32 *, 0x150) = fn_801EFB1C(M2C_FIELD(arg0, f32 *, 0x110), (f32) lbl_9_rodata_128);
    M2C_FIELD(arg0, s32 *, 0x130) = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x128) != -1) {
        goto block_77;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x12C) != -1) {
        goto block_77;
    }
    M2C_FIELD(arg0, s32 *, 0x138) = 0;
block_77:
    M2C_FIELD(arg0, s32 *, 0x158) = 0xE;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x1C;
    M2C_FIELD(arg0, s32 *, 0x11C) = (s32) (M2C_FIELD(arg0, s32 *, 0x11C) + 1);
block_78:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x148) != 0) {
        goto block_123;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x140) == 0) {
        goto block_123;
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x110);
    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x130);
    temp_r31 = fn_801EFB1C(temp_f2 - (f32) M2C_FIELD(arg0, u32 *, 0x150), temp_f2);
    if (temp_r0_4 == 3) {
        goto block_111;
    }
    if (temp_r0_4 >= 3) {
        goto block_86;
    }
    if (temp_r0_4 == 1) {
        goto block_98;
    }
    if ((temp_r0_4 >= 1) != 0) {
        goto block_101;
    }
    if (temp_r0_4 >= 0) {
        goto block_89;
    }
    goto block_123;
block_86:
    if (temp_r0_4 == 5) {
        goto block_116;
    }
    if (temp_r0_4 >= 5) {
        goto block_123;
    }
    goto block_114;
block_89:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x128) != (s32) M2C_FIELD(arg0, s32 *, 0x120)) {
        goto block_94;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x12C) != (s32) M2C_FIELD(arg0, s32 *, 0x124)) {
        goto block_94;
    }
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) + 1);
    temp_r5_3 = (void *) (M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C));
    M2C_FIELD(arg0, s32 *, 0x14C) = (s32) (M2C_FIELD(temp_r5_3, s32 *, 0x70) - M2C_FIELD(temp_r5_3, s32 *, 0x24));
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_9_rodata_CC;
    M2C_FIELD(arg0, s32 *, 0x138) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x48);
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 5) == 0) {
        goto block_93;
    }
    fn_800C3B24((void *) M2C_FIELD(arg0, s32 *, 0x40), M2C_FIELD(arg0, s32 *, 0x138) - 1, 0);
block_93:
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
    goto block_123;
block_94:
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 5) == 0) {
        goto block_97;
    }
    if (!(M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x6C) & 0x40000)) {
        goto block_97;
    }
    fn_800C3B24((void *) M2C_FIELD(arg0, s32 *, 0x40), M2C_FIELD(arg0, s32 *, 0x138), 0);
block_97:
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
block_98:
    temp_r5_4 = M2C_FIELD(arg0, u32 *, 0x154);
    if (temp_r31 < temp_r5_4) {
        goto block_100;
    }
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) lbl_9_rodata_D0;
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
    goto block_101;
block_100:
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) (lbl_9_rodata_D0 - ((f32) (temp_r5_4 - temp_r31) / (f32) temp_r5_4));
    goto block_123;
block_101:
    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x118) + 1;
    M2C_FIELD(arg0, s32 *, 0x118) = temp_r3_6;
    if ((u16) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (temp_r3_6 * 0x4C)), s32 *, 0x20) != 2) {
        goto block_104;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x148) != 0) {
        goto block_111;
    }
    lbl_9_bss_274 = 7;
    fn_8_4144(M2C_FIELD(arg0, u32 *, 0xBC), 0, M2C_FIELD(M2C_FIELD(arg0, void **, 0x190), s16 *, 0x70) - 1, 0);
    fn_8_4174(M2C_FIELD(arg0, u32 *, 0xBC), 0, 0);
    M2C_FIELD(arg0, s32 *, 0xE8) = (s32) (*(M2C_FIELD(arg0, u8 **, 0x190) + (lbl_9_bss_274 * 0x10)) - 1);
    M2C_FIELD((M2C_FIELD(arg0, u8 **, 0x190) + (lbl_9_bss_274 * 0x10)), s8 *, 6) = 1;
    M2C_FIELD(arg0, s32 *, 0xFC) = 0;
    M2C_FIELD(arg0, s32 *, 0x148) = 1;
    goto block_111;
block_104:
    temp_r3_7 = M2C_FIELD(arg0, s32 *, 0x128);
    if (temp_r3_7 == (s32) M2C_FIELD(arg0, s32 *, 0x120)) {
        goto block_106;
    }
    M2C_FIELD(arg0, s32 *, 0x120) = temp_r3_7;
    M2C_FIELD(arg0, s32 *, 0x128) = -1;
    goto block_107;
block_106:
    M2C_FIELD(arg0, s32 *, 0x120) = temp_r3_7;
block_107:
    temp_r3_8 = M2C_FIELD(arg0, s32 *, 0x12C);
    if (temp_r3_8 == (s32) M2C_FIELD(arg0, s32 *, 0x124)) {
        goto block_109;
    }
    M2C_FIELD(arg0, s32 *, 0x124) = temp_r3_8;
    M2C_FIELD(arg0, s32 *, 0x12C) = -1;
    goto block_110;
block_109:
    M2C_FIELD(arg0, s32 *, 0x124) = temp_r3_8;
block_110:
    temp_r4_3 = (void *) (M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C));
    M2C_FIELD(arg0, s32 *, 0x14C) = (s32) (M2C_FIELD(temp_r4_3, s32 *, 0x70) - M2C_FIELD(temp_r4_3, s32 *, 0x24));
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_9_rodata_CC;
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
block_111:
    temp_r5_5 = M2C_FIELD(arg0, u32 *, 0x154);
    temp_r3_9 = temp_r5_5 * 2;
    if (temp_r31 < temp_r3_9) {
        goto block_113;
    }
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) lbl_9_rodata_CC;
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
    goto block_123;
block_113:
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) ((f32) (temp_r3_9 - temp_r31) / (f32) temp_r5_5);
    goto block_123;
block_114:
    if (temp_r31 < (u32) (M2C_FIELD(arg0, s32 *, 0x158) + (M2C_FIELD(arg0, u32 *, 0x154) * 2))) {
        goto block_123;
    }
    M2C_FIELD(arg0, s32 *, 0x138) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x48);
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
block_116:
    if (temp_r31 < (u32) (M2C_FIELD(arg0, s32 *, 0x15C) + (M2C_FIELD(arg0, u32 *, 0x154) * 2))) {
        goto block_123;
    }
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 5) == 0) {
        goto block_120;
    }
    if (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x20) & 0x40000) {
        goto block_120;
    }
    fn_800C3B24((void *) M2C_FIELD(arg0, s32 *, 0x40), M2C_FIELD(arg0, s32 *, 0x138) - 1, 0);
block_120:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x118) != 0) {
        goto block_122;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_9_rodata_160);
block_122:
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
block_123:
    if ((u32) M2C_FIELD(arg0, u32 *, 0xBC) == 0U) {
        goto block_126;
    }
    fn_8_4DDC();
    if ((s32) lbl_80385AF4 >= 0x32) {
        goto block_126;
    }
    fn_8_4DDC(M2C_FIELD(arg0, u32 *, 0xBC));
block_126:
    return;
}
