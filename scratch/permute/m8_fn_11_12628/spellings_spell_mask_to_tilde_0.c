#include "types.h"

extern M2C_UNK fn_11_38D38();
M2C_UNK fn_11_3A150(s32 *, f32 *);                  /* extern */
M2C_UNK fn_11_3A2A8(void *, f32 *);                 /* extern */
M2C_UNK fn_11_3A300(f32 *, void *, void *, f32 *, f32, f32); /* extern */
M2C_UNK fn_11_3C948(s32, void *, void *, void *);   /* extern */
u32 fn_11_416B8(u32, s32, s32);                     /* extern */
M2C_UNK fn_11_42154(void *, f32 *, f32 *, M2C_UNK); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_BAC;
__declspec(section ".data") extern f32 lbl_11_rodata_BB4;
__declspec(section ".data") extern const f32 lbl_11_rodata_BB8;
__declspec(section ".data") extern f32 lbl_11_rodata_BC0;
__declspec(section ".data") extern const f32 lbl_11_rodata_BC4;
__declspec(section ".data") extern const f32 lbl_11_rodata_BC8;
__declspec(section ".data") extern f32 lbl_11_rodata_BCC;
__declspec(section ".data") extern f32 lbl_11_rodata_BD0;
__declspec(section ".data") extern f32 lbl_11_rodata_BD4;
__declspec(section ".data") extern f32 lbl_11_rodata_BD8;
__declspec(section ".data") extern f32 lbl_11_rodata_BDC;
__declspec(section ".data") extern f32 lbl_11_rodata_BE0;
__declspec(section ".data") extern f32 lbl_11_rodata_BE4;
__declspec(section ".data") extern f32 lbl_11_rodata_BEC;
__declspec(section ".data") extern f32 lbl_11_rodata_BF0;
__declspec(section ".data") extern f32 lbl_11_rodata_BF4;
__declspec(section ".data") extern f32 lbl_11_rodata_BF8;
__declspec(section ".data") extern f32 lbl_11_rodata_C00;
__declspec(section ".data") extern f32 lbl_11_rodata_C10;
__declspec(section ".data") extern f32 lbl_11_rodata_C14;
__declspec(section ".data") extern f32 lbl_11_rodata_C18;
__declspec(section ".data") extern f32 lbl_11_rodata_C1C;
__declspec(section ".data") extern f32 lbl_11_rodata_C20;
extern M2C_UNK lbl_802A2B50;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_spA4;
    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp2C;
    extern M2C_UNK arg_spA8;
    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp64;
    extern M2C_UNK arg_sp68;
    extern M2C_UNK arg_sp14;
void fn_11_12628(u8 *arg0, void *arg_sp0, s32 arg_sp10, s32 arg_sp18, s32 arg_sp20, s32 arg_sp28, f32 arg_sp30, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44, M2C_UNK arg_sp48, M2C_UNK arg_sp54, f32 arg_sp58, f32 arg_sp60, f32 arg_sp6C, f32 arg_sp70, f32 arg_sp74, M2C_UNK arg_sp78, M2C_UNK arg_sp84, f32 arg_sp88, s32 arg_sp90, s32 arg_sp94, s32 arg_sp98, f32 arg_spA0, f32 arg_spB0, f32 arg_spB4, f32 arg_spB8, M2C_UNK arg_spC0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r31_3;
    s32 var_r0;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x130 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 != 2) {
        if ((temp_r0 < 2) != 0) {
            if (temp_r0 != 0) {
                if (temp_r0 < 0) {
                    return;
                }
                M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
                M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
                M2C_FIELD(arg0, f32 *, 0x184) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
                fn_801269FC(NULL, arg0 + 0x110);
                var_f1 = M2C_FIELD(arg0, f32 *, 0x164);
                if (lbl_11_rodata_BC4 == var_f1) {
                    *((s32 *) &var_f1) = lbl_11_rodata_BD8;
                }
                if ((fn_80126A4C(var_f1, var_f1, ((s32)0), ((s32)0), ((s32)0)) < 0) && (lbl_11_rodata_BE0 == M2C_BITWISE(f32, fn_80061EE4(lbl_11_rodata_BDC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))))) {
                    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                }
            } else {
                fn_11_3C948(M2C_FIELD(arg0, s32 *, 0x100), arg0 + 0x150, arg0 + 0x15C, arg0 + 0x160);
                if ((lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x150)) && (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x154)) && (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x158))) {
                    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
                    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
                    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
                }
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x84);
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) (temp_f1 + lbl_11_rodata_BF0);
                M2C_FIELD(arg0, f32 *, 0x168) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 4, temp_f1);
                M2C_FIELD(arg0, f32 *, 0x164) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 3);
                M2C_FIELD(arg0, s32 *, 0x198) = (s32) ((lbl_11_rodata_BCC * (lbl_80385B08 * fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 9))) / lbl_11_rodata_BD0);
                if (lbl_11_rodata_BC4 == (f32) M2C_FIELD(arg0, s32 *, 0x198)) {
                    M2C_FIELD(arg0, s32 *, 0x198) = 0x800;
                }
                M2C_FIELD(arg0, f32 *, 0x128) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 1);
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x128)) {
                    M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_BB4;
                }
                M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) lbl_11_rodata_BD4;
                M2C_FIELD(arg0, f32 *, 0x19C) = (f32) lbl_11_rodata_BB8;
                fn_801269FC(NULL, arg0 + 0x110);
                M2C_FIELD(arg0, s32 *, 0x11C) = -1;
                fn_8015E8A8(&arg_spB0, arg0 + 0x110, arg0 + 0x80);
                fn_8015E904(&arg_spB0, &arg_spB0);
                fn_11_3A150((u32) arg0 + (int *) 0x90, &arg_spB0);
                M2C_FIELD(arg0, u32 *, 0x1FC) = -1U;
                M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
            }
        } else if (temp_r0 < 4) {
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x124);
            if (lbl_11_rodata_BC4 == temp_f1_2) {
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
                M2C_FIELD(arg0, f32 *, 0x124) = (f32) (temp_f1_2 - lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x124) < lbl_11_rodata_BC4) {
                    M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_11_rodata_BC4;
                }
            }
            fn_8015E8A8(&arg_spB0, arg0 + 0x110, arg0 + 0x80);
            *((s32 *) &arg_spA4) = arg_spB4;
            *((s32 *) &arg_spA0) = arg_spB0;
            arg_spA8 = arg_spB8;
            arg_spA4 = lbl_11_rodata_BC4;
            temp_f31 = M2C_BITWISE(f32, fn_8015ECE4(arg_spB8, arg_spB0, ((s32)0), ((s32)0)));
            fn_11_3A150(&arg_sp90, &arg_spB0);
            temp_r31 = (s32) lbl_80385AFC / 4;
            M2C_FIELD(arg0, u32 *, 0x90) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x90), arg_sp90, temp_r31);
            M2C_FIELD(arg0, u32 *, 0x94) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x94), arg_sp94, temp_r31);
            M2C_FIELD(arg0, u32 *, 0x98) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x98), arg_sp98, temp_r31);
            fn_11_3A2A8(arg0 + 0x90, &arg_spB0);
            M2C_FIELD(arg0, f32 *, 0x18C) = (f32) (lbl_11_rodata_C10 * (temp_f31 - lbl_11_rodata_C14));
            fn_8015E8DC(arg0 + 0x180, &arg_spB0, (s32) &lbl_80385B08);
            var_r0 = 0;
            if ((temp_f31 > lbl_11_rodata_C14) && (M2C_FIELD(arg0, f32 *, 0x84) < (lbl_11_rodata_BF4 + M2C_FIELD(arg0, f32 *, 0x114)))) {
                var_r0 = 1;
            }
            if (var_r0 == 1) {
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x1F8)) {
                    M2C_FIELD(arg0, u32 *, 0x1FC) = fn_800911D4(0x1AU, (u32) (arg0 + 0x80), 0U, (u32) arg0, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_BB8, lbl_11_rodata_BC4);
                }
                M2C_FIELD(arg0, f32 *, 0x184) = (f32) ((lbl_11_rodata_BF8 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x184));
                M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1F8) + lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x1F8) > lbl_11_rodata_BB8) {
                    M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) lbl_11_rodata_BB8;
                }
                arg_sp28 = M2C_FIELD(arg0, s32 *, 0x1F0);
                arg_sp2C = M2C_FIELD(arg0, s32 *, 0x1F4);
                fn_800D23DC(&arg_sp28);
                arg_sp20 = M2C_FIELD(arg0, s32 *, 0x1F0);
                arg_sp24 = M2C_FIELD(arg0, s32 *, 0x1F4);
                fn_800D1780((u32) &arg_sp20, 0xFFU, 0xFFU, 0xFFU, (u32) (s32) (lbl_11_rodata_BC0 * M2C_FIELD(arg0, f32 *, 0x1F8)), -1U);
            } else {
                M2C_FIELD(arg0, f32 *, 0x184) = (f32) -((lbl_11_rodata_BF8 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x184));
                M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1F8) - lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x1F8) < lbl_11_rodata_BC4) {
                    M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) lbl_11_rodata_BC4;
                }
                arg_sp18 = M2C_FIELD(arg0, s32 *, 0x1F0);
                arg_sp1C = M2C_FIELD(arg0, s32 *, 0x1F4);
                fn_800D23DC(&arg_sp18);
                arg_sp10 = M2C_FIELD(arg0, s32 *, 0x1F0);
                arg_sp14 = M2C_FIELD(arg0, s32 *, 0x1F4);
                fn_800D1780((u32) &arg_sp10, 0xFFU, 0xFFU, 0xFFU, (u32) (s32) (lbl_11_rodata_BC0 * M2C_FIELD(arg0, f32 *, 0x1F8)), -1U);
                if (lbl_11_rodata_BC4 == M2C_FIELD(arg0, f32 *, 0x1F8)) {
                    M2C_FIELD(arg0, u32 *, 0x1FC) = fn_80091020(M2C_FIELD(arg0, u32 *, 0x1FC), lbl_11_rodata_BC4);
                }
            }
            var_f1_3 = M2C_FIELD(arg0, f32 *, 0x164);
            if (lbl_11_rodata_BC4 == var_f1_3) {
                var_f1_3 = lbl_11_rodata_BC8;
            }
            temp_ret = fn_80126A4C(var_f1_3, var_f1_3, ((s32)0), ((s32)0), ((s32)0));
            if (temp_ret < 0) {
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x120);
                if (lbl_11_rodata_BC4 == temp_f2) {
                    if (fn_801264EC(arg0 + 0x80, (s32) (u32) (u64) temp_ret) < 0) {
                        arg_sp6C = M2C_FIELD(arg0, f32 *, 0x80);
                        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x84);
                        arg_sp70 = temp_f2_2;
                        temp_f1_3 = temp_f2_2 - lbl_11_rodata_C18;
                        temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x88);
                        arg_sp74 = temp_f2_3;
                        arg_sp70 = temp_f1_3;
                        arg_sp74 = temp_f2_3 + lbl_11_rodata_C1C;
                        fn_11_3A300(&arg_sp6C, arg0 + 0x80, arg0 + 0x90, &lbl_11_rodata_C1C, temp_f1_3, temp_f2_3);
                        fn_801269FC(NULL, &arg_sp78);
                        fn_8015E8A8(&arg_sp84, &arg_sp78, &arg_sp6C);
                        temp_f31_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                        temp_r31_2 = ((fn_80015AB8(0) & 0x3FF) + M2C_FIELD(arg0, u32 *, 0x94)) - 0x200;
                        arg_sp88 += (lbl_11_rodata_BEC * (f32) (fn_80015AB8(0) % 10)) - lbl_11_rodata_BDC;
                        arg_sp60 = fn_8015F068(temp_r31_2);
                        arg_sp68 = fn_8015EFD0(temp_r31_2);
                        if (lbl_11_rodata_BC4 != temp_f31_2) {
                            arg_sp64 = arg_sp88 / temp_f31_2;
                        } else {
                            arg_sp64 = lbl_11_rodata_BC4;
                        }
                        fn_11_42154(arg0, &arg_sp6C, &arg_sp60, 0x78);
                        fn_8015D1C4();
                        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
                        temp_ret_2 = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        temp_ret_3 = fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret_2, ((s32)0), M2C_BITWISE(f32, temp_ret_2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        fn_8015D660(M2C_FIELD(arg0, u32 *, 0x98), (u32) (u64) temp_ret_3, ((s32)0), M2C_BITWISE(f32, temp_ret_3), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        fn_8015D25C(arg0 + 0x1B0);
                        fn_800CF3D0((u32) arg0, 0x78U, (u32) (arg0 + 0x1B0), 0U, 1U, lbl_11_rodata_BB8);
                        M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
                        return;
                    }
                    arg_sp3C = M2C_FIELD(arg0, f32 *, 0x80);
                    temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x84);
                    arg_sp40 = temp_f2_4;
                    temp_f1_4 = temp_f2_4 - lbl_11_rodata_C18;
                    temp_f2_5 = M2C_FIELD(arg0, f32 *, 0x88);
                    arg_sp44 = temp_f2_5;
                    arg_sp40 = temp_f1_4;
                    arg_sp44 = temp_f2_5 + lbl_11_rodata_C1C;
                    fn_11_3A300(&arg_sp3C, arg0 + 0x80, arg0 + 0x90, &lbl_11_rodata_C1C, temp_f1_4, temp_f2_5);
                    fn_801269FC(NULL, &arg_sp48);
                    fn_8015E8A8(&arg_sp54, &arg_sp48, &arg_sp3C);
                    temp_f31_3 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    temp_r31_3 = ((fn_80015AB8(0) & 0xFFF) + M2C_FIELD(arg0, u32 *, 0x94)) - 0x800;
                    arg_sp58 += (lbl_11_rodata_C20 * (f32) (fn_80015AB8(0) % 100)) - lbl_11_rodata_BAC;
                    arg_sp30 = fn_8015F068(temp_r31_3);
                    arg_sp38 = fn_8015EFD0(temp_r31_3);
                    if (lbl_11_rodata_BC4 != temp_f31_3) {
                        arg_sp34 = arg_sp58 / temp_f31_3;
                    } else {
                        arg_sp34 = lbl_11_rodata_BC4;
                    }
                    fn_11_42154(arg0, &arg_sp3C, &arg_sp30, 0x78);
                    fn_8015D1C4();
                    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
                    temp_ret_4 = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    temp_ret_5 = fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret_4, ((s32)0), M2C_BITWISE(f32, temp_ret_4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D660(M2C_FIELD(arg0, u32 *, 0x98), (u32) (u64) temp_ret_5, ((s32)0), M2C_BITWISE(f32, temp_ret_5), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D25C(arg0 + 0x1B0);
                    fn_800CF3D0((u32) arg0, 0x78U, (u32) (arg0 + 0x1B0), 0U, 1U, lbl_11_rodata_BB8);
                    M2C_FIELD(arg0, f32 *, 0x120) = (f32) (lbl_11_rodata_C00 * M2C_FIELD(arg0, f32 *, 0x128));
                    return;
                }
                M2C_FIELD(arg0, f32 *, 0x120) = (f32) (temp_f2 - lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x120) < lbl_11_rodata_BC4) {
                    M2C_FIELD(arg0, f32 *, 0x120) = (f32) lbl_11_rodata_BC4;
                }
            }
        }
    }
}
