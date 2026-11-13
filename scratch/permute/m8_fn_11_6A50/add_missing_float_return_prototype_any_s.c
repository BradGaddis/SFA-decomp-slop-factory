#include "types.h"

extern M2C_UNK fn_11_38D38();
M2C_UNK fn_11_3A300(M2C_UNK *, void *, u32 *, M2C_UNK, u32, u32); /* extern */
M2C_UNK fn_11_415E8(void *, void *, f32 *, f32, f32); /* extern */
s32 fn_11_416B8(s32, s32, s32);                     /* extern */
M2C_UNK fn_11_41E04(M2C_UNK *, s32, void *);        /* extern */
M2C_UNK fn_11_42154(void *, void *, void *, M2C_UNK); /* extern */
M2C_UNK fn_11_42174(void *, void *, void *, M2C_UNK); /* extern */
M2C_UNK fn_11_42A0C(void *, void *, void *, M2C_UNK); /* extern */
extern M2C_UNK fn_11_78E0();
__declspec(section ".data") extern M2C_UNK lbl_11_data_C0;
__declspec(section ".data") extern f32 lbl_11_rodata_7A8;
__declspec(section ".data") extern const f32 lbl_11_rodata_7AC;
__declspec(section ".data") extern f32 lbl_11_rodata_7B0;
__declspec(section ".data") extern f32 lbl_11_rodata_7B4;
__declspec(section ".data") extern f32 lbl_11_rodata_7B8;
__declspec(section ".data") extern f32 lbl_11_rodata_7BC;
__declspec(section ".data") extern f32 lbl_11_rodata_7C0;
__declspec(section ".data") extern f32 lbl_11_rodata_7C4;
__declspec(section ".data") extern f32 lbl_11_rodata_7D0;
__declspec(section ".data") extern f32 lbl_11_rodata_7D4;
__declspec(section ".data") extern f32 lbl_11_rodata_7D8;
__declspec(section ".data") extern f32 lbl_11_rodata_7DC;
__declspec(section ".data") extern f64 lbl_11_rodata_7E0;
extern u32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern u8 lbl_80385C90;

    extern M2C_UNK arg_sp134;
    extern M2C_UNK arg_spE8;
    extern M2C_UNK arg_spE4;
    extern M2C_UNK arg_spC8;
    extern M2C_UNK arg_spC4;
    extern M2C_UNK arg_spD8;
    extern M2C_UNK arg_spD4;
    extern M2C_UNK arg_sp138;
    extern M2C_UNK arg_sp108;
    extern M2C_UNK arg_sp104;
    extern M2C_UNK arg_sp118;
    extern M2C_UNK arg_sp114;
    extern M2C_UNK arg_sp94;
    extern M2C_UNK arg_sp90;
    extern M2C_UNK arg_sp88;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_sp7C;
    extern M2C_UNK arg_sp74;
    extern M2C_UNK arg_sp6C;
    extern M2C_UNK arg_sp5C;
    extern M2C_UNK arg_spAC;
    extern M2C_UNK arg_spA8;
    extern M2C_UNK arg_spA0;
    extern M2C_UNK arg_sp9C;
    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp3C;
    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp24;
void fn_11_6A50(u8 *arg0, void *arg_sp0, s32 arg_sp10, s32 arg_sp14, M2C_UNK arg_sp18, s32 arg_sp20, M2C_UNK arg_sp28, s32 arg_sp30, s32 arg_sp38, s32 arg_sp40, s32 arg_sp48, s32 arg_sp4C, M2C_UNK arg_sp50, s32 arg_sp58, M2C_UNK arg_sp60, s32 arg_sp68, s32 arg_sp70, s32 arg_sp78, f32 arg_sp80, f32 arg_sp8C, f32 arg_sp98, f32 arg_spA4, M2C_UNK arg_spB0, f32 arg_spC0, f32 arg_spD0, u32 arg_spE0, M2C_UNK arg_spF0, f32 arg_sp100, f32 arg_sp110, M2C_UNK arg_sp120, f32 arg_sp130, M2C_UNK arg_sp140, M2C_UNK arg_sp150, M2C_UNK arg_sp184, f32 arg_sp18C, f32 arg_sp190, f32 arg_sp194, f32 arg_sp198, f32 arg_sp19C, f32 arg_sp1A0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 var_f1;
    f32 var_f31;
    f64 var_f1_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r31;
    s32 var_r5;
    s32 var_r5_2;
    s8 var_r0;
    u32 temp_r0;
    u32 temp_r3_3;
    u32 temp_r7;
    u32 temp_r8;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    void *temp_r31;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_4;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x1F0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    temp_r31 = (u8 *)&lbl_11_data_C0 + (M2C_FIELD(arg0, s32 *, 0x114) * 0x50);
    fn_801269FC(NULL, &arg_sp140);
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x90);
    arg_spE0 = temp_r0;
    temp_r7 = temp_r0 * -1;
    arg_spE4 = M2C_FIELD(arg0, u32 *, 0x94);
    temp_r8 = M2C_FIELD(arg0, u32 *, 0x98);
    *((s32 *) &arg_spE8) = temp_r8;
    arg_spE0 = temp_r7;
    arg_spE4 = 0U;
    arg_spE8 = temp_r8 * -1;
    fn_11_3A300(&arg_sp140, arg0 + 0x80, &arg_spE0, 0, temp_r7, temp_r8);
    arg_sp130 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp134 = temp_f2;
    arg_sp138 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp134 = temp_f2 + (M2C_FIELD(temp_r31, f32 *, 0x34) + (M2C_FIELD(temp_r31, f32 *, 0x14) + M2C_FIELD(temp_r31, f32 *, 0x24)));
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0_2 != 3) {
        if (temp_r0_2 < 3) {
            if (temp_r0_2 != 1) {
                if (temp_r0_2 < 1) {
                    if (temp_r0_2 < 0) {

                    } else {
                        arg_spD0 = M2C_FIELD(arg0, f32 *, 0x80);
                        arg_spD4 = M2C_FIELD(arg0, f32 *, 0x84);
                        arg_spD8 = M2C_FIELD(arg0, f32 *, 0x88);
                        temp_f1 = M2C_BITWISE(f32, fn_80065284((u32) &arg_spD0, (u32) &arg_sp184, 0U, 0x20U, lbl_11_rodata_7B0));
                        M2C_FIELD(arg0, u32 *, 0x94) = 0U;
                        ((s32)0);
                        if (temp_f1 == lbl_11_rodata_7AC) {
                            temp_r3 = arg0 + 0x90;
                            arg_spC0 = arg_sp18C;
                            arg_spC4 = arg_sp190;
                            arg_spC8 = arg_sp194;
                            fn_11_415E8(temp_r3, temp_r3, &arg_spC0, arg_sp190, arg_sp18C);
                            M2C_FIELD(arg0, f32 *, 0x80) = arg_sp198;
                            M2C_FIELD(arg0, f32 *, 0x84) = arg_sp19C;
                            M2C_FIELD(arg0, f32 *, 0x88) = arg_sp1A0;
                        }
                        M2C_FIELD(arg0, s32 *, 0x150) = 0xC000;
                        temp_r3_2 = M2C_FIELD(arg0, void **, 0x1AC);
                        if (temp_r3_2 == NULL) {
                            var_r0 = 0;
                        } else {
                            var_r0 = (s8) M2C_FIELD(temp_r3_2, u8 *, 0x12);
                        }
                        M2C_FIELD(arg0, s32 *, 0x154) = (s32) (var_r0 << 0xD);
                        M2C_FIELD(arg0, s32 *, 0x158) = 0;
                        M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
                        M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
                        M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
                        M2C_FIELD(arg0, f32 *, 0x130) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x1AC), 1);
                        if (lbl_11_rodata_7AC == M2C_FIELD(arg0, f32 *, 0x130)) {
                            M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_11_rodata_7B4;
                        }
                        M2C_FIELD(arg0, f32 *, 0x134) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x1AC), 6);
                        if (lbl_11_rodata_7AC == M2C_FIELD(arg0, f32 *, 0x134)) {
                            M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_7B8;
                        }
                        M2C_FIELD(arg0, f32 *, 0x138) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x1AC), 7);
                        if (lbl_11_rodata_7AC == M2C_FIELD(arg0, f32 *, 0x138)) {
                            M2C_FIELD(arg0, f32 *, 0x138) = (f32) lbl_11_rodata_7B0;
                        }
                        M2C_FIELD(arg0, f32 *, 0x13C) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x1AC), 8);
                        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                    }
                } else {
                    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) - lbl_80385B08);
                    if (M2C_FIELD(arg0, f32 *, 0x124) < lbl_11_rodata_7AC) {
                        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                    }
                }
            } else {
                fn_801269FC(NULL, &arg_sp140);
                arg_sp110 = M2C_FIELD(arg0, f32 *, 0x80);
                arg_sp114 = M2C_FIELD(arg0, f32 *, 0x84);
                arg_sp118 = M2C_FIELD(arg0, f32 *, 0x88);
                var_f1 = fn_11_38D38(M2C_FIELD(arg0, void **, 0x1AC), 3);
                if (lbl_11_rodata_7AC == var_f1) {
                    var_f1 = lbl_11_rodata_7A8;
                }
                temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x1DC);
                var_r31 = 0;
                ((s32)0);
                if (temp_f2_2 == lbl_11_rodata_7AC) {
                    if (fn_80126A4C(var_f1, var_f1, ((s32)0), ((s32)0), ((s32)0)) < 0) {
                        arg_sp100 = lbl_11_rodata_7AC;
                        arg_sp104 = lbl_11_rodata_7BC;
                        arg_sp108 = lbl_11_rodata_7AC;
                        fn_8015D1C4();
                        temp_ret = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        temp_ret_2 = fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        fn_8015D660(M2C_FIELD(arg0, u32 *, 0x98), (u32) (u64) temp_ret_2, ((s32)0), M2C_BITWISE(f32, temp_ret_2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        fn_8015EAE8(&arg_sp100, &arg_sp100);
                        fn_8015E874(&arg_sp100, arg0 + 0x80, &arg_sp100);
                        temp_ret_3 = fn_80061EE4(lbl_11_rodata_7C0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        if (M2C_BITWISE(f32, temp_ret_3) < lbl_11_rodata_7AC) {
                            if ((u8) !lbl_80385C90) {
                                if (fn_801264EC(arg0 + 0x80, (s32) (u32) (u64) temp_ret_3) < 0) {
                                    var_r31 = 1;
                                }
                            } else {
                                var_r31 = 1;
                            }
                        }
                        M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) lbl_11_rodata_7B4;
                    }
                } else {
                    M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) (temp_f2_2 - lbl_80385B08);
                }
                if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) != (s32) M2C_FIELD(arg0, s32 *, 0x100)) {
                    var_r31 = 1;
                }
                if (var_r31 != 0) {
                    M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) lbl_11_rodata_7AC;
                    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x10C) != 0) {
                        fn_11_78E0(arg0, arg0 + 0x150, arg0 + 0x90, M2C_FIELD(arg0, s32 *, 0x118));
                        arg_sp48 = 0;
                        arg_sp4C = -1;
                        fn_800D335C((u32) &arg_sp50, (u32) &arg_sp48, (u32) arg0, 0x8AU, 0U, 0U, 0U, 1U, lbl_11_rodata_7C4);
                        arg_sp58 = arg_sp48;
                        arg_sp5C = arg_sp4C;
                        fn_800D2EF8(&arg_sp58, (s32) (arg0 + 0x160));
                        fn_800D335C((u32) &arg_sp60, (u32) &arg_sp48, (u32) arg0, 0x89U, 0U, 0U, 0U, 1U, lbl_11_rodata_7AC);
                        arg_sp68 = arg_sp48;
                        arg_sp6C = arg_sp4C;
                        fn_800D2EF8(&arg_sp68, (s32) (arg0 + 0x160));
                        arg_sp70 = arg_sp48;
                        arg_sp74 = arg_sp4C;
                        fn_800D24DC(&arg_sp70);
                        arg_sp78 = arg_sp48;
                        arg_sp7C = arg_sp4C;
                        fn_800D32DC(&arg_sp78, 0, ((s32)0), ((s32)0));
                        M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_11_rodata_7C4;
                    } else {
                        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                    }
                }
            }
        } else if (temp_r0_2 != 5) {
            if (temp_r0_2 < 5) {
                fn_8015E8A8(&arg_spF0, &arg_sp140, &arg_sp130);
                var_f1_2 = M2C_BITWISE(f64, fn_800319F0((u32) (arg0 + 0x104), (u32) (arg0 + 0x108), (u32) &arg_spF0, M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0)));
                if ((s32) M2C_FIELD(arg0, s32 *, 0x114) != 0) {
                    temp_r5 = M2C_FIELD(arg0, s32 *, 0x104);
                    if ((temp_r5 < 0x8000) && (var_f1_2 = lbl_11_rodata_7E0, temp_f2_3 = M2C_FIELD(temp_r31, f32 *, 0x40), (((f32) temp_r5 > temp_f2_3) != 0))) {
                        M2C_FIELD(arg0, s32 *, 0x104) = (s32) temp_f2_3;
                    } else if (temp_r5 > -0x8000) {
                        var_f1_2 = lbl_11_rodata_7E0;
                        temp_f2_4 = M2C_FIELD(temp_r31, f32 *, 0x44);
                        if ((f32) temp_r5 < temp_f2_4) {
                            M2C_FIELD(arg0, s32 *, 0x104) = (s32) temp_f2_4;
                        }
                    }
                } else {
                    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0xF4);
                    if (0x2A > temp_r0_3) {
                        if (temp_r0_3 != 0x27) {
                            if (temp_r0_3 < 0x27) {
                                goto block_73;
                            }
                            temp_r4 = M2C_FIELD(arg0, s32 *, 0x104);
                            if ((temp_r4 < 0x8000) && (temp_r4 > 0)) {
                                M2C_FIELD(arg0, s32 *, 0x104) = 0;
                            }
                        } else {
                            goto block_73;
                        }
                    } else {
block_73:
                        temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x104);
                        if ((temp_r4_2 < 0x8000) && (temp_r4_2 > 0x800)) {
                            M2C_FIELD(arg0, s32 *, 0x104) = 0x800;
                        }
                    }
                }
                var_r5 = (s32) ((lbl_11_rodata_7D4 * (lbl_80385B08 * fn_11_38D38(M2C_FIELD(arg0, void **, 0x1AC), 0xA, var_f1_2))) / lbl_11_rodata_7D8);
                if (var_r5 == 0) {
                    var_r5 = (s32) (((u32) lbl_80385AFC >> 0x1FU) + lbl_80385AFC) >> 1;
                }
                M2C_FIELD(arg0, s32 *, 0x150) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(arg0, s32 *, 0x104), var_r5);
                var_r5_2 = (s32) ((lbl_11_rodata_7D4 * (lbl_80385B08 * fn_11_38D38(M2C_FIELD(arg0, void **, 0x1AC), 9))) / lbl_11_rodata_7D8);
                if (!var_r5_2) {
                    var_r5_2 = (s32) (((u32) lbl_80385AFC >> 0x1FU) + lbl_80385AFC) >> 1;
                }
                M2C_FIELD(arg0, s32 *, 0x154) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x154), M2C_FIELD(arg0, s32 *, 0x108), var_r5_2);
                fn_11_78E0(arg0, arg0 + 0x150, arg0 + 0x90, M2C_FIELD(arg0, s32 *, 0x118));
                M2C_FIELD(arg0, f32 *, 0x12C) = (f32) (M2C_FIELD(arg0, f32 *, 0x12C) + lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x12C) > M2C_FIELD(arg0, f32 *, 0x130)) {
                    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) + 1);
                    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0xF4);
                    if (temp_r0_4 != 0x36) {
                        if (temp_r0_4 < 0x36) {
                            if (temp_r0_4 != 0x28) {
                                if (temp_r0_4 < 0x28) {
                                    goto block_94;
                                }
                                if (temp_r0_4 < 0x2A) {
                                    fn_800CF3D0((u32) arg0, 0x5DU, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
                                    fn_11_42A0C(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x5D);
                                } else {
                                    goto block_94;
                                }
                            } else {
                                fn_800CF3D0((u32) arg0, 0x5CU, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
                                arg_sp80 = M2C_FIELD(arg0, f32 *, 0x1C0);
                                arg_sp84 = M2C_FIELD(arg0, f32 *, 0x1C4);
                                arg_sp88 = M2C_FIELD(arg0, f32 *, 0x1C8);
                                arg_sp8C = M2C_FIELD(arg0, f32 *, 0x1B0);
                                arg_sp90 = M2C_FIELD(arg0, f32 *, 0x1B4);
                                arg_sp94 = M2C_FIELD(arg0, f32 *, 0x1B8);
                                arg_sp84 = lbl_11_rodata_7AC;
                                arg_sp90 = lbl_11_rodata_7AC;
                                fn_8015E904(&arg_sp80, &arg_sp80);
                                fn_8015E904(&arg_sp8C, &arg_sp8C);
                                if (fn_8015ECBC(&arg_sp80, &arg_sp8C) > lbl_11_rodata_7D0) {
                                    fn_11_42174(arg0, arg0 + 0x1D0, arg0 + 0x1B0, 0x5C);
                                } else {
                                    fn_11_42174(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x5C);
                                }
                            }
                        } else if (temp_r0_4 != 0x46) {
                            if ((temp_r0_4 >= 0x46) || (temp_r0_4 < 0x45)) {
                                goto block_94;
                            }
                            fn_800CF3D0((u32) arg0, 0x82U, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
                            fn_11_42154(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x82);
                        } else {
                            fn_800CF3D0((u32) arg0, 0x83U, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
                            fn_11_42154(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x83);
                        }
                    } else {
block_94:
                        fn_800CF3D0((u32) arg0, 0x5BU, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
                        fn_11_42154(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x5B);
                    }
                    M2C_FIELD(arg0, s32 *, 0x110) = 0;
                    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_7AC;
                }
                if (((s32) M2C_FIELD(arg0, s32 *, 0x10C) != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x110) == 0)) {
                    temp_f2_5 = M2C_FIELD(arg0, f32 *, 0x130);
                    if ((temp_f2_5 > lbl_11_rodata_7C4) && (M2C_FIELD(arg0, f32 *, 0x124) > lbl_11_rodata_7C4) && (M2C_FIELD(arg0, f32 *, 0x12C) > (temp_f2_5 - lbl_11_rodata_7C4))) {
                        arg_sp10 = 0;
                        arg_sp14 = -1;
                        fn_800D335C((u32) &arg_sp18, (u32) &arg_sp10, (u32) arg0, 0x8AU, 0U, 0U, 0U, 1U, lbl_11_rodata_7C4);
                        arg_sp20 = arg_sp10;
                        arg_sp24 = arg_sp14;
                        fn_800D2EF8(&arg_sp20, (s32) (arg0 + 0x160));
                        fn_800D335C((u32) &arg_sp28, (u32) &arg_sp10, (u32) arg0, 0x89U, 0U, 0U, 0U, 1U, lbl_11_rodata_7AC);
                        arg_sp30 = arg_sp10;
                        arg_sp34 = arg_sp14;
                        fn_800D2EF8(&arg_sp30, (s32) (arg0 + 0x160));
                        arg_sp38 = arg_sp10;
                        arg_sp3C = arg_sp14;
                        fn_800D24DC(&arg_sp38);
                        arg_sp40 = arg_sp10;
                        arg_sp44 = arg_sp14;
                        fn_800D32DC(&arg_sp40, 0, ((s32)0), ((s32)0));
                        M2C_FIELD(arg0, s32 *, 0x110) = 1;
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(arg0, f32 *, 0x124) == lbl_11_rodata_7AC) {
                    M2C_FIELD(arg0, s32 *, 0x11C) = 1;
                    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                }
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(arg0, f32 *, 0x128) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x128) < lbl_11_rodata_7AC) {
                M2C_FIELD(arg0, s32 *, 0x34) = 1;
            }
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x120) = fn_11_38D38(M2C_FIELD(arg0, void **, 0x1AC), 1);
        M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(arg0, f32 *, 0x134);
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x138);
        M2C_FIELD(arg0, f32 *, 0x128) = temp_f1_2;
        M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_7AC;
        fn_11_78E0(arg0, arg0 + 0x150, arg0 + 0x90, M2C_FIELD(arg0, s32 *, 0x118), temp_f1_2);
        temp_r0_5 = M2C_FIELD(arg0, s16 *, 0xF4);
        if (temp_r0_5 != 0x36) {
            if (temp_r0_5 < 0x36) {
                if (temp_r0_5 != 0x28) {
                    if (temp_r0_5 < 0x28) {
                        goto block_53;
                    }
                    if (temp_r0_5 < 0x2A) {
                        fn_800CF3D0((u32) arg0, 0x5DU, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
                        fn_11_42A0C(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x5D);
                    } else {
                        goto block_53;
                    }
                } else {
                    fn_800CF3D0((u32) arg0, 0x5CU, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
                    arg_sp98 = M2C_FIELD(arg0, f32 *, 0x1C0);
                    arg_sp9C = M2C_FIELD(arg0, f32 *, 0x1C4);
                    arg_spA0 = M2C_FIELD(arg0, f32 *, 0x1C8);
                    arg_spA4 = M2C_FIELD(arg0, f32 *, 0x1B0);
                    arg_spA8 = M2C_FIELD(arg0, f32 *, 0x1B4);
                    arg_spAC = M2C_FIELD(arg0, f32 *, 0x1B8);
                    arg_sp9C = lbl_11_rodata_7AC;
                    arg_spA8 = lbl_11_rodata_7AC;
                    fn_8015E904(&arg_sp98, &arg_sp98);
                    fn_8015E904(&arg_spA4, &arg_spA4);
                    if (fn_8015ECBC(&arg_sp98, &arg_spA4) > lbl_11_rodata_7D0) {
                        fn_11_42174(arg0, arg0 + 0x1D0, arg0 + 0x1B0, 0x5C);
                    } else {
                        fn_11_42174(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x5C);
                    }
                }
            } else if (temp_r0_5 != 0x46) {
                if ((temp_r0_5 >= 0x46) || (temp_r0_5 < 0x45)) {
                    goto block_53;
                }
                fn_800CF3D0((u32) arg0, 0x82U, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
                fn_11_42154(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x82);
            } else {
                fn_800CF3D0((u32) arg0, 0x83U, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
                fn_11_42154(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x83);
            }
        } else {
block_53:
            fn_800CF3D0((u32) arg0, 0x5BU, (u32) (arg0 + 0x160), 0U, 1U, lbl_11_rodata_7C4);
            fn_11_42154(arg0, arg0 + 0x1D0, arg0 + 0x1C0, 0x5B);
        }
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    }
    M2C_FIELD(arg0, s32 *, 0x100) = (s32) M2C_FIELD(arg0, s16 *, 0xDE);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x140);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x144);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x148);
    /* add `extern f32 fn_8001DBB8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_3 = fn_8001DBB8(0U);
    if (temp_r3_3 != 0) {
        temp_r3_4 = M2C_FIELD(temp_r3_3, void **, 0x100);
        if ((temp_r3_4 != NULL) && ((u8) M2C_FIELD(temp_r3_4, u8 *, 4) == 6)) {
            var_f31 = lbl_11_rodata_7DC;
        } else {
            var_f31 = lbl_11_rodata_7BC;
        }
        fn_11_41E04(&arg_spB0, M2C_FIELD(arg0, s32 *, 0xC0), arg0 + 0x40);
        fn_8015E8A8(&arg_sp120, &arg_sp140, &arg_spB0);
        if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) < var_f31) {
            fn_8001F548((u32) arg0, 0U);
        }
    }
}
