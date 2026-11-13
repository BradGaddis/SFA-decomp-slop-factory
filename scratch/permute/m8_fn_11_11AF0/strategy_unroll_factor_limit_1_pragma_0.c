#pragma ppc_unroll_factor_limit 1
#include "types.h"

void *fn_11_33FCC(u8, s16, s32);                    /* extern */
void *fn_11_340BC(u8, s16, M2C_UNK, s32);           /* extern */
M2C_UNK fn_11_35DFC(void *, s32);                   /* extern */
f32 fn_11_38D38(void *, M2C_UNK);                   /* extern */
M2C_UNK fn_11_3A150(s32 *, f32 *);                  /* extern */
M2C_UNK fn_11_3A2A8(void *, f32 *);                 /* extern */
M2C_UNK fn_11_3C238(u32, void *, f32, f32);         /* extern */
M2C_UNK fn_11_3C948(void *, void *, void *, void *); /* extern */
s16 fn_11_3D8E0(void *);                            /* extern */
u32 fn_11_416B8(u32, s32, s32);                     /* extern */
u64 memset(s32, M2C_UNK, M2C_UNK);                  /* extern */
extern void fn_11_1312C();
extern void fn_11_3BF48();
__declspec(section ".data") extern f32 lbl_11_rodata_BB0;
__declspec(section ".data") extern f32 lbl_11_rodata_BB4;
__declspec(section ".data") extern f32 lbl_11_rodata_BB8;
__declspec(section ".data") extern f32 lbl_11_rodata_BC4;
__declspec(section ".data") extern f32 lbl_11_rodata_BC8;
__declspec(section ".data") extern f32 lbl_11_rodata_BCC;
__declspec(section ".data") extern f32 lbl_11_rodata_BD0;
__declspec(section ".data") extern f32 lbl_11_rodata_BD4;
__declspec(section ".data") extern f32 lbl_11_rodata_BD8;
__declspec(section ".data") extern f32 lbl_11_rodata_BDC;
__declspec(section ".data") extern f32 lbl_11_rodata_BE0;
__declspec(section ".data") extern f32 lbl_11_rodata_BE4;
__declspec(section ".data") extern f32 lbl_11_rodata_BE8;
__declspec(section ".data") extern f32 lbl_11_rodata_BEC;
__declspec(section ".data") extern f32 lbl_11_rodata_BF0;
__declspec(section ".data") extern f32 lbl_11_rodata_BF4;
__declspec(section ".data") extern f32 lbl_11_rodata_BF8;
__declspec(section ".data") extern f32 lbl_11_rodata_BFC;
__declspec(section ".data") extern f32 lbl_11_rodata_C00;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern void *lbl_80386450;

    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp1C;
void fn_11_11AF0(u8 *arg0, void *arg_sp0, s32 arg_sp10, s32 arg_sp18, s32 arg_sp20, s32 arg_sp24, s32 arg_sp28, s32 arg_sp2C, s32 arg_sp30, s32 arg_sp34, s32 arg_sp38, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, f32 arg_sp60, M2C_UNK arg_sp70) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_r0;
    s32 temp_r29;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    void *temp_r0_2;
    void *temp_r29_2;
    void *temp_r31;
    void *temp_r3;
    void *var_r4;
    void *temp_r3_2;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xE0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x1C) = (s32) saved_reg_r29;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    temp_r31 = M2C_FIELD(arg0, void **, 0x100);
    if (temp_r0 != 2) {
        if (2 > temp_r0) {
            if (temp_r0 != 0) {
                if (temp_r0 < 0) {

                } else {
                    temp_r3 = fn_11_340BC(M2C_FIELD(temp_r31, u8 *, 0xE), M2C_FIELD(temp_r31, s16 *, 0xA), 0x14, M2C_FIELD(arg0, s32 *, 0x13C));
                    if (temp_r3 != NULL) {
                        fn_11_35DFC(arg0 + 0x110, M2C_FIELD(temp_r3, s32 *, 0x10));
                        fn_8015E8A8(&arg_sp60, arg0 + 0x110, arg0 + 0x80);
                        fn_8015E904(&arg_sp60, &arg_sp60);
                        (int *) fn_11_3A150((int *) arg0 + 0x90, &arg_sp60);
                        M2C_FIELD(arg0, f32 *, 0x18C) = (f32) M2C_FIELD(temp_r3, f32 *, 4);
                        fn_8015E8DC(arg0 + 0x170, &arg_sp60, (s32) &lbl_80385B08);
                        M2C_FIELD(arg0, s32 *, 0x140) = (s32) M2C_FIELD(temp_r3, s32 *, 0x1C);
                        M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
                        M2C_FIELD(arg0, f32 *, 0x184) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
                        M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
                        fn_8015E8A8(&arg_sp60, arg0 + 0x110, arg0 + 0x80);
                        M2C_FIELD(arg0, f32 *, 0x130) = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                        M2C_FIELD(arg0, s32 *, 0x138) = 1;
                        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                    } else {
                        fn_801269FC(NULL, arg0 + 0x110);
                        M2C_FIELD(arg0, s32 *, 0x11C) = -1;
                        fn_8015E8A8(&arg_sp60, arg0 + 0x110, arg0 + 0x80);
                        fn_8015E904(&arg_sp60, &arg_sp60);
                        (int *) fn_11_3A150((int *) arg0 + 0x90, &arg_sp60);
                        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                    }
                }
            } else {
                fn_11_3C948(temp_r31, arg0 + 0x150, arg0 + 0x15C, arg0 + 0x160);
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x15C)) {
                    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_11_rodata_BC8;
                }
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x160)) {
                    M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_11_rodata_BC8;
                }
                M2C_FIELD(arg0, f32 *, 0x168) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x100), 4);
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x168)) {
                    M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_11_rodata_BC8;
                }
                M2C_FIELD(arg0, f32 *, 0x164) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x100), 3);
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x164)) {
                    M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_11_rodata_BC8;
                }
                M2C_FIELD(arg0, s32 *, 0x198) = (s32) ((lbl_11_rodata_BCC * (lbl_80385B08 * fn_11_38D38(M2C_FIELD(arg0, void **, 0x100), 9))) / lbl_11_rodata_BD0);
                if (lbl_11_rodata_BC4 == (f32) M2C_FIELD(arg0, s32 *, 0x198)) {
                    M2C_FIELD(arg0, s32 *, 0x198) = 0x800;
                }
                M2C_FIELD(arg0, f32 *, 0x128) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x100), 1);
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x128)) {
                    M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_BB4;
                }
                M2C_FIELD(arg0, f32 *, 0x1A0) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x100), 6);
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x1A0)) {
                    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) lbl_11_rodata_BD4;
                }
                M2C_FIELD(arg0, f32 *, 0x19C) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x100), 7);
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x19C)) {
                    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) lbl_11_rodata_BB0;
                }
                M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            }
            goto block_55;
        }
        if (temp_r0 != 4) {
            if (temp_r0 < 4) {
                M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
                M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
                M2C_FIELD(arg0, f32 *, 0x184) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
                fn_801269FC(NULL, arg0 + 0x110);
                var_f1 = M2C_FIELD(arg0, f32 *, 0x164);
                if (lbl_11_rodata_BC4 == var_f1) {
                    var_f1 = lbl_11_rodata_BD8;
                }
                if ((fn_80126A4C(var_f1, var_f1, ((s32)0), ((s32)0), ((s32)0)) < 0) && (lbl_11_rodata_BE0 == M2C_BITWISE(f32, fn_80061EE4(lbl_11_rodata_BDC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))))) {
                    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                    return;
                }
                goto block_55;
            }
            goto block_55;
        }
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x124);
        if (lbl_11_rodata_BC4 == temp_f1) {
            fn_801269FC(NULL, arg0 + 0x110);
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + lbl_11_rodata_BD4);
            var_f1_2 = M2C_FIELD(arg0, f32 *, 0x15C);
            if (lbl_11_rodata_BC4 == var_f1_2) {
                var_f1_2 = lbl_11_rodata_BC8;
            }
            if (fn_80126A4C(var_f1_2, var_f1_2, ((s32)0), ((s32)0), ((s32)0)) > 0) {
                M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_11_rodata_BE4;
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
                M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) (temp_f1 - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x124) < lbl_11_rodata_BC4) {
                M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_11_rodata_BC4;
            }
        }
        fn_8015E8A8(&arg_sp50, arg0 + 0x110, arg0 + 0x80);
        temp_f31 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        fn_11_3A150(&arg_sp30, &arg_sp50);
        temp_r29 = (s32) lbl_80385AFC / 4;
        M2C_FIELD(arg0, u32 *, 0x90) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x90), arg_sp30, temp_r29);
        M2C_FIELD(arg0, u32 *, 0x94) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x94), arg_sp34, temp_r29);
        M2C_FIELD(arg0, u32 *, 0x98) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x98), arg_sp38, temp_r29);
        fn_11_3A2A8(arg0 + 0x90, &arg_sp60);
        fn_8015E904(&arg_sp50, &arg_sp50);
        if (temp_f31 > lbl_11_rodata_BE8) {
            M2C_FIELD(arg0, f32 *, 0x170) = arg_sp50;
            M2C_FIELD(arg0, f32 *, 0x174) = arg_sp54;
            M2C_FIELD(arg0, f32 *, 0x178) = arg_sp58;
        } else {
            M2C_FIELD(arg0, f32 *, 0x18C) = (f32) fabs(lbl_11_rodata_BEC * (temp_f31 - lbl_11_rodata_BE8));
        }
        fn_8015E8DC(arg0 + 0x180, &arg_sp60, ((s32)0));
        if (temp_f31 > lbl_11_rodata_BF0) {
            if (M2C_FIELD(arg0, f32 *, 0x84) < (lbl_11_rodata_BF4 + M2C_FIELD(arg0, f32 *, 0x114))) {
                M2C_FIELD(arg0, f32 *, 0x184) = (f32) ((lbl_11_rodata_BF8 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x184));
            } else {
                M2C_FIELD(arg0, f32 *, 0x184) = (f32) -((lbl_11_rodata_BF8 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x184));
            }
        } else if (M2C_FIELD(arg0, f32 *, 0x84) < (lbl_11_rodata_BD4 + M2C_FIELD(arg0, f32 *, 0x114))) {
            M2C_FIELD(arg0, f32 *, 0x184) = (f32) ((lbl_11_rodata_BDC * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x184));
        } else {
            M2C_FIELD(arg0, f32 *, 0x184) = (f32) -((lbl_11_rodata_BDC * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x184));
        }
        goto block_55;
    }
    fn_8015E8A8(&arg_sp60, arg0 + 0x110, arg0 + 0x80);
    temp_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    if (temp_f1_2 > M2C_FIELD(arg0, f32 *, 0x130)) {
        M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        M2C_FIELD(arg0, s32 *, 0x13C) = (s32) (M2C_FIELD(arg0, s32 *, 0x13C) + 1);
        temp_r3_2 = fn_11_33FCC(M2C_FIELD(temp_r31, u8 *, 0xE), M2C_FIELD(temp_r31, s16 *, 0xA), M2C_FIELD(arg0, s32 *, 0x140));
        if ((s16) M2C_FIELD(temp_r3_2, s16 *, 0) == 0x14) {
            fn_11_35DFC(arg0 + 0x110, M2C_FIELD(temp_r3_2, s32 *, 0x10));
            fn_8015E8A8(&arg_sp60, arg0 + 0x110, arg0 + 0x80);
            fn_8015E904(&arg_sp60, &arg_sp60);
            fn_11_3A150((u32) arg0 + (int *) 0x90, &arg_sp60);
            M2C_FIELD(arg0, f32 *, 0x18C) = (f32) M2C_FIELD(temp_r3_2, f32 *, 4);
            fn_8015E8DC(arg0 + 0x170, &arg_sp60, (s32) &lbl_80385B08);
            M2C_FIELD(arg0, s32 *, 0x140) = (s32) M2C_FIELD(temp_r3_2, s32 *, 0x1C);
            fn_8015E8A8(&arg_sp60, arg0 + 0x110, arg0 + 0x80);
            M2C_FIELD(arg0, f32 *, 0x130) = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x184) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            M2C_FIELD(arg0, s32 *, 0x138) = 1;
        } else {
            fn_801269FC(NULL, arg0 + 0x110);
            M2C_FIELD(arg0, s32 *, 0x11C) = -1;
            fn_8015E8A8(&arg_sp60, arg0 + 0x110, arg0 + 0x80);
            fn_8015E904(&arg_sp60, &arg_sp60);
            fn_11_3A150((u32) arg0 + (int *) 0x90, &arg_sp60);
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            M2C_FIELD(arg0, s32 *, 0x138) = 0;
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x130) = temp_f1_2;
    }
block_55:
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp44 = temp_f1_3;
    arg_sp48 = M2C_FIELD(arg0, f32 *, 0x88);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xF4) == 0x104) {
        arg_sp44 = temp_f1_3 - lbl_11_rodata_BFC;
    } else {
        arg_sp44 = temp_f1_3 - lbl_11_rodata_C00;
    }
    fn_8015D1C4();
    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
    temp_ret = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_ret_2 = fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D660(M2C_FIELD(arg0, u32 *, 0x98), (u32) (u64) temp_ret_2, ((s32)0), M2C_BITWISE(f32, temp_ret_2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(arg0 + 0x1B0);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x120);
    if (lbl_11_rodata_BC4 < temp_f3) {
        M2C_FIELD(arg0, f32 *, 0x120) = (f32) (temp_f3 - lbl_80385B08);
        if ((M2C_FIELD(arg0, f32 *, 0x120) < lbl_11_rodata_C00) && (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x12C))) {
            arg_sp28 = 0;
            arg_sp2C = -1;
            fn_800D335C((u32) &arg_sp20, 0U, (u32) arg0, 0x8DU, 0U, 0U, 0U, 1U, lbl_11_rodata_BB8);
            arg_sp28 = arg_sp20;
            arg_sp2C = arg_sp24;
            arg_sp18 = arg_sp20;
            arg_sp1C = arg_sp24;
            fn_800D23DC(&arg_sp18);
            arg_sp10 = arg_sp28;
            arg_sp14 = arg_sp2C;
            fn_800D2EF8(&arg_sp10, (s32) (arg0 + 0x1B0));
            M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_BB8;
        }
        if (M2C_FIELD(arg0, f32 *, 0x120) < lbl_11_rodata_BC4) {
            temp_r29_2 = M2C_FIELD(arg0, void **, 0x100);
            var_r4 = arg0;
            if ((void *) lbl_80386450 != NULL) {
                temp_r0_2 = M2C_FIELD(lbl_80386450, void **, 0x10C);
                if (temp_r0_2 != NULL) {
                    var_r4 = temp_r0_2;
                }
            }
            temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) var_r4, -1, 0x170);
            temp_r3_3 = temp_ret_3;
            if (temp_r3_3 != 0) {
                M2C_FIELD(temp_r3_3, void **, 0x100) = temp_r29_2;
                fn_8002010C(temp_r3_3, 4U, M2C_BITWISE(f32, temp_ret_3), ((s32)0));
                M2C_FIELD(temp_r3_3, s8 *, 0xAC) = 2;
                M2C_FIELD(temp_r3_3, s16 *, 0xF4) = fn_11_3D8E0(M2C_FIELD(temp_r3_3, void **, 0x100));
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_11_1312C);
                M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *) (&fn_11_3BF48);
                M2C_FIELD(temp_r3_3, f32 *, 0x80) = arg_sp40;
                M2C_FIELD(temp_r3_3, f32 *, 0x84) = arg_sp44;
                M2C_FIELD(temp_r3_3, f32 *, 0x88) = arg_sp48;
                fn_11_3C238(temp_r3_3, M2C_FIELD(temp_r3_3, void **, 0x100), arg_sp44, arg_sp40);
                M2C_FIELD(temp_r3_3, s16 *, 0xE4) = 0;
                temp_r4 = (u32) memset(temp_r3_3 + 0x104, 0, 0x2C);
                M2C_FIELD(temp_r3_3, u16 *, 0x12C) = 0x68U;
                temp_r3_4 = fn_8001F194((u32) M2C_FIELD(temp_r3_3, u16 *, 0x12C), temp_r4);
                M2C_FIELD(temp_r3_3, s8 *, 0x124) = 1;
                M2C_FIELD(temp_r3_3, f32 *, 0x114) = (f32) ((f32) M2C_FIELD(temp_r3_4, s16 *, 0xC) / lbl_11_rodata_BD8);
                M2C_FIELD(temp_r3_3, s8 *, 0x12E) = 4;
                M2C_FIELD(temp_r3_3, u32 *, 0x104) = temp_r3_3;
                M2C_FIELD(temp_r3_3, s32 *, 0x128) = 0x670;
                fn_800D12C0((s32) temp_r3_3, (s32) M2C_FIELD(temp_r3_3, u16 *, 0x12C), temp_r3_3 + 0x40, temp_r3_3 + 0x80, 1);
            }
            fn_800CF3D0((u32) arg0, 0x68U, (u32) (arg0 + 0x1B0), 0U, 1U, lbl_11_rodata_BB8);
        }
    } else {
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x164);
        if (fn_80126A4C(temp_f1_4, temp_f1_4, temp_f3, ((s32)0), ((s32)0)) < 0) {
            M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
            M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_BC4;
        }
    }
}
