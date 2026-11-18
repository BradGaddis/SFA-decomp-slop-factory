#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern M2C_UNK fn_801819CC();                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80248C90;
__declspec(section ".data") extern M2C_UNK lbl_802D1660;
__declspec(section ".data") extern M2C_UNK lbl_802FA170;
extern s32 lbl_80385940;
extern s32 lbl_80385944;
extern s32 lbl_80385948;
extern void *lbl_80386030;
extern s32 lbl_80386034;
extern f32 lbl_80386908;
extern const f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern void *lbl_803869E0;
extern f32 lbl_80388E20;

void fn_800A6738(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, M2C_UNK arg_sp8) {
    s32 sp18;
    s8 spD0;
    u32 b0;
    s32 *sp9C;
    M2C_UNK *sp98;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    f64 sp70;
    f64 sp68;
    f64 sp60;
    f64 sp58;
    f64 sp50;
    f64 sp48;
    f64 sp40;
    f64 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    M2C_UNK spA0;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r22;
    s32 temp_r24;
    s32 temp_r26;
    s32 temp_r3_2;
    s8 *temp_r27;
    u32 temp_r22_2;
    u32 temp_r23;
    u32 temp_r25;
    u8 temp_r3;
    u8 *temp_r28;
    void *temp_r30;
    s8 *phi_r27;
    s32 phi_r25;
    u32 phi_r3;
    f32 phi_f30;
    f32 phi_f31;
    s32 phi_r26;

    u32 saved_reg_r26;
    phi_r26 = saved_reg_r26;
    if (((s32)0)) {
        sp38 = (f64) farg0;
        sp40 = (f64) farg1;
        sp48 = (f64) farg2;
        sp50 = (f64) farg3;
        sp58 = (f64) farg4;
        sp60 = (f64) farg5;
        sp68 = (f64) farg6;
        sp70 = (f64) farg7;
    }
    sp18 = ((s32)0);
    sp1C = ((s32)0);
    sp20 = ((s32)0);
    sp24 = ((s32)0);
    sp28 = ((s32)0);
    sp2C = ((s32)0);
    sp30 = ((s32)0);
    sp34 = ((s32)0);
    sp94 = 0x01000000;
    sp98 = &arg_sp8;
    sp9C = &sp18;
    fn_801F7400(&spD0, ((s32)0), (s32) &sp94);
    temp_r28 = (u8 *)&lbl_802D1660 + 0x2C0;
    temp_r30 = (u8 *)&lbl_802D1660 + 0x260;
    temp_r24 = M2C_FIELD(temp_r28, s32 *, 0xC);
    phi_r27 = &spD0;
    phi_r25 = 1;
    phi_f30 = (f32) M2C_FIELD(temp_r28, u32 *, 4);
    phi_f31 = (f32) M2C_FIELD(temp_r28, u32 *, 8);
loop_15:
    temp_r3 = *phi_r27;
    if ((s8) temp_r3) {
        if ((s8) temp_r3 != 0xD) {
            if ((s8) temp_r3 < 0xD) {
                if ((s8) temp_r3 != 0xA) {
                    goto block_9;
                }
                phi_r27 += 1;
                phi_f30 = (f32) temp_r24;
                phi_f31 += (f32) M2C_FIELD(temp_r28, u8 *, 0x24) * M2C_FIELD(temp_r30, f32 *, 0x24);
            } else {
block_9:
                M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) M2C_FIELD(temp_r28, f32 *, 0x18);
                M2C_FIELD(temp_r30, f32 *, 0x24) = (f32) M2C_FIELD(temp_r28, f32 *, 0x1C);
                temp_r27 = (signed char *) (fn_80132BA8(phi_r27, &sp88, &sp84, &sp80, &sp7C));
                lbl_80386034 = sp88;
                phi_r27 = temp_r27;
                if (phi_r25 != 0) {
                    temp_r22 = lbl_80386034;
                    temp_r26 = fn_8017528C();
                    fn_8018687C(0U, 0U, 0U, 0x80000U, 0U);
                    fn_80186694(0, (s32) M2C_FIELD(lbl_80386030, u16 *, 0x1E), (s32) M2C_FIELD(lbl_80386030, u16 *, 0x20), 8);
                    fn_80186430(0U, 0U, 0U, 5U, 1U, 1U, 1U, 0U, lbl_80388E20, lbl_80388E20, lbl_80388E20);
                    fn_80186B70(0U, 1U, 0U, 0U, 1U, 0U, 0U);
                    fn_80186794(0, temp_r22);
                    fn_80186E00((s32) ((u8 *)&lbl_802D1660 + 0x320), 0xC0000, 1);
                    fn_80186A80(0, 0xC0000, 2);
                    phi_r26 = temp_r26;
                    if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x18) != 0) {
                        phi_r3 = (u32) (u8) (fn_80141898() == 0);
                    } else {
                        phi_r3 = 1U;
                    }
                    fn_801891D4(phi_r3, lbl_8038691C, lbl_80386918, lbl_80386914, lbl_80386910, lbl_8038690C, lbl_80386908, ((s32)0));
                    /* add `extern f32 fn_801EFB1C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r22_2 = fn_801EFB1C(lbl_80386910, ((s32)0));
                    temp_r23 = fn_801EFB1C(lbl_80386914, ((s32)0));
                    temp_r25 = fn_801EFB1C(lbl_80386918, ((s32)0));
                    fn_80189314(fn_801EFB1C(lbl_8038691C, ((s32)0)), (s32) temp_r25, (s32) temp_r23, (s32) temp_r22_2);
                    fn_801884DC((u32) &lbl_802FA170, 1U);
                    sp78 = M2C_FIELD(temp_r28, s32 *, 0x27);
                    fn_80184810(4, &sp78);
                    PSMTXIdentity((s32) &spA0);
                    fn_80187990((u32) &spA0, 0U, 1U, ((s32)0));
                    fn_80187260((u32) (temp_r28 + 0x2C), 0U);
                    sp8 = 0x3C;
                    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, ((s32)0));
                    fn_80181D70(0U);
                    fn_801824C4(1, 1, 1);
                    fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
                    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
                    sp8 = 1;
                    spC = 0;
                    fn_80185370(0U, 0xFU, 8U, 0xAU, 0xFU, 0U, 0U, 0U);
                    sp8 = 1;
                    spC = 0;
                    sp10 = 0;
                    sp14 = 0;
                    fn_801855BC(0U, 7U, 4U, 5U, 7U, 0U, 0U, 0U);
                    fn_801849A4(4U, 0U, 0U, 0U, 0U, 0U, 2U, ((s32)0));
                    fn_801849A4(5U, 0U, 0U, 0U, 0U, 0U, 2U, ((s32)0));
                    fn_801861BC(7U, 0U, 0U, 7U, 0U);
                    fn_8018507C(0, 0, 0);
                    fn_80184FD0(1U, 4U, 5U, 0xFU, (u32) (u8) lbl_80385940, (u32) (u8) lbl_80385944, (u32) (u8) lbl_80385948);
                    fn_801819CC(&lbl_80248C90);
                    fn_80182458(0);
                    phi_r25 = 0;
                }
                fn_800A63E4(sp88, (s32) (s16) phi_f30, (s32) (s16) phi_f31, (s32) (s16) sp84, (s32) (s16) sp80, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                phi_f30 += ((f32) sp7C * M2C_FIELD(temp_r30, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(temp_r28, u8 *, 0x26);
            }
        } else {
            phi_r27 += 1;
        }
        goto loop_15;
    }
    M2C_FIELD(temp_r28, s32 *, 0xC) = temp_r24;
    M2C_FIELD(temp_r28, u32 *, 4) = fn_801EFB1C(phi_f30, ((s32)0));
    M2C_FIELD(temp_r28, u32 *, 8) = fn_801EFB1C(phi_f31, ((s32)0));
    fn_801818A4();
    temp_r3_2 = fn_8017528C();
    if (!phi_r25) {
        sp8C = phi_r26;
        sp90 = temp_r3_2 - phi_r26;
        if ((u32) M2C_FIELD(&lbl_802D1660, u32 *, 0x2C0) != 0U) {
            fn_80176734(&sp8C, 1, 1);
            return;
        }
        fn_80176990(&sp8C, 1, 1);
    }
}
