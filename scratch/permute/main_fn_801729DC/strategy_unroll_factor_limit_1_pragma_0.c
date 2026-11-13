#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA090;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA440;
__declspec(section ".data") extern M2C_UNK lbl_802FAC00;
__declspec(section ".data") extern M2C_UNK lbl_802FACE0;
extern s32 lbl_8038591C;
extern f32 lbl_80386900;
extern f32 lbl_80386904;
extern f32 lbl_80386948;
extern f32 lbl_8038694C;
extern u32 lbl_80386950;
extern u32 lbl_80386954;
extern s32 lbl_80386990;
extern s32 lbl_80386994;
extern void *lbl_80386AF0;
extern const f32 lbl_8038AD88;
extern const f32 lbl_8038AD8C;
extern const f32 lbl_8038AD90;

u32 fn_801729DC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    M2C_UNK *sp44;
    u8 sp40;
    M2C_UNK sp3C;
    M2C_UNK sp38;
    u32 sp34;
    u32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    u32 sp20;
    s32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 *temp_r3_9;
    u32 phi_r3;
    u32 phi_r24;
    u8 phi_r5;
    u8 *phi_r26;
    u32 phi_r25;
    u8 *phi_r27;
    f32 phi_f31;
    u32 phi_r23;
    f32 phi_f31_2;

    u8 *sp43;
    u8 *sp42;
    u8 *sp41;
    sp4C = fn_8017528C();
    if (arg3 & ~0xFFFEFFFF) {
        sp20 = lbl_80386954;
        phi_r3 = 0U;
        if ((s32) M2C_FIELD(&lbl_802FA090, s32 *, 4) != 0) {
            phi_r3 = lbl_80386950;
        }
        fn_80184CB0(phi_r3, (u32) &sp20, lbl_80386954, ((s32)0), ((s32)0), ((s32)0), ((s32)0), lbl_8038694C, lbl_80386948, lbl_80386904, lbl_80386900, ((s32)0));
        fn_80189A30((u32) M2C_FIELD(&lbl_802FA440, u8 *, 0), (u32) M2C_FIELD(&lbl_802FA440, u16 *, 2));
    } else {
        sp1C = lbl_8038591C;
        fn_80184CB0(0U, (u32) &sp1C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), lbl_8038AD88, lbl_8038AD8C, lbl_8038AD90, lbl_8038AD8C, ((s32)0));
    }
    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AD88) {
        fn_801884DC((u32) &lbl_802FA1F0, 1U);
    } else {
        fn_801884DC((u32) &lbl_802FA1F0, 0U);
    }
    temp_r0 = arg2 + 0x10000;
    if (temp_r0 == -0xFU) {
        fn_8017A97C((s32) arg2);
        fn_8017AD2C(&sp3C, &sp38, &sp34, &sp30, 0x43300000, ((s32)0), ((s32)0), ((s32)0));
        sp28 = 0;
        sp2C = 0;
    } else {
        if (temp_r0 == -0x10U) {
            fn_8017A97C((s32) arg2);
        }
        fn_8017B5CC((s32) arg2, &sp34, &sp30, &sp2C, &sp28);
    }
    temp_f30 = lbl_8038AD8C / (f32) sp34;
    temp_f29 = lbl_8038AD8C / (f32) sp30;
    fn_8016F2BC((s32) arg3, &sp2C);
    temp_f31_2 = lbl_8038AD88;
    temp_r30 = fn_8017F550(0, (s32) arg2, sp2C, sp28);
    fn_8017B684((s32) arg2, NULL, NULL, &sp24);
    phi_f31 = temp_f31_2;
    phi_f31_2 = temp_f31_2;
    if ((s32) temp_r30 != 0xD) {
        fn_80172EF8(0, (s32) arg3, 0, sp24, 0);
    } else {
        fn_80172EF8(2, (s32) arg3, 0, sp24, 0);
    }
    fn_8018898C((s32) &lbl_802FA0B0, 0);
    phi_r24 = 0U;
    phi_r26 = (void *) arg0;
    phi_r23 = 0U;
loop_26:
    if ((phi_r24 < arg1) != 0) {
        phi_r5 = 0x98U;
        phi_r27 = M2C_FIELD(phi_r26, void **, 4);
        if ((u32) (arg3 & 0x8000) != 0) {
            phi_r5 = 0xA0U;
        }
        temp_r3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3 + 1);
        *temp_r3 = phi_r5;
        temp_r3_2 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
        M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_2 + 2);
        *temp_r3_2 = (u16) M2C_FIELD(phi_r26, u32 *, 0);
        phi_r25 = 0U;
loop_24:
        temp_r0_2 = M2C_FIELD(phi_r26, u32 *, 0);
        if (phi_r25 < temp_r0_2) {
            temp_r3_3 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            sp10 = M2C_FIELD(phi_r27, f32 *, 0);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_3 + 4);
            *temp_r3_3 = sp10;
            spC = M2C_FIELD(phi_r27, f32 *, 4);
            temp_r3_4 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            sp8 = M2C_FIELD(phi_r27, f32 *, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_4 + 4);
            *temp_r3_4 = spC;
            temp_r3_5 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_5 + 4);
            *temp_r3_5 = sp8;
            temp_f31_3 = phi_f31_2 + -(M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * M2C_FIELD(phi_r27, f32 *, 8)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * M2C_FIELD(phi_r27, f32 *, 0)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * M2C_FIELD(phi_r27, f32 *, 4)))));
            phi_f31 = temp_f31_3;
            phi_f31_2 = temp_f31_3;
            phi_f31_2 = temp_f31_3;
            if ((u32) (arg3 & 4) != 0) {
                fn_8016F308((s32) &sp40, (s32) (phi_r27 + 0x10));
            }
            temp_r3_6 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_6 + 1);
            *temp_r3_6 = sp40;
            temp_r3_7 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_7 + 1);
            *temp_r3_7 = (unsigned char) sp41;
            temp_r3_8 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_8 + 1);
            *temp_r3_8 = (unsigned char) sp42;
            temp_r3_9 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_9 + 1);
            *temp_r3_9 = (unsigned char) sp43;
            temp_r3_10 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            sp18 = M2C_FIELD(phi_r27, f32 *, 0x20) * temp_f30;
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_10 + 4);
            sp14 = M2C_FIELD(phi_r27, f32 *, 0x24) * temp_f29;
            *temp_r3_10 = sp18;
            temp_r3_11 = M2C_FIELD(lbl_80386AF0, u8 **, 8);
            M2C_FIELD(lbl_80386AF0, u8 **, 8) = (u8 *) (temp_r3_11 + 4);
            *temp_r3_11 = sp14;
            phi_r25 += 1;
            phi_r27 += 0x30;
            goto loop_24;
        }
        phi_r24 += 1;
        phi_r26 += 8;
        phi_r23 += temp_r0_2;
        goto loop_26;
    }
    fn_801818A4();
    sp50 = fn_8017528C() - sp4C;
    temp_f31 = phi_f31 / (f32) phi_r23;
    if ((s32) temp_r30 != 0xD) {
        sp44 = &lbl_802FAC00;
        sp48 = lbl_80386994;
    } else {
        sp44 = &lbl_802FACE0;
        sp48 = lbl_80386990;
    }
    if (arg3 & 0x400) {
        return fn_80176990(&sp44, 2, 2);
    }
    if (arg3 & 0x0F000000) {
        return fn_80176A14((u32) &sp44, 2U, 2U, temp_f31);
    }
    return fn_80176834((u32) &sp44, 2U, 2U, temp_f31);
}
