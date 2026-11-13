#include "types.h"

extern M2C_UNK fn_11_38D38();
extern M2C_UNK fn_11_416B8();
__declspec(section ".data") extern f32 lbl_11_rodata_1028;
__declspec(section ".data") extern f32 lbl_11_rodata_102C;
__declspec(section ".data") extern f32 lbl_11_rodata_1030;
__declspec(section ".data") extern f32 lbl_11_rodata_1034;
__declspec(section ".data") extern f32 lbl_11_rodata_1038;
__declspec(section ".data") extern f32 lbl_11_rodata_103C;
__declspec(section ".data") extern f32 lbl_11_rodata_1040;
__declspec(section ".data") extern f32 lbl_11_rodata_1044;
__declspec(section ".data") extern f32 lbl_11_rodata_1048;
__declspec(section ".data") extern f32 lbl_11_rodata_104C;
__declspec(section ".data") extern f32 lbl_11_rodata_1050;
__declspec(section ".data") extern f32 lbl_11_rodata_1054;
extern M2C_UNK lbl_802A2B50;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp54;
    extern M2C_UNK arg_sp68;
    extern M2C_UNK arg_sp24;
s32 fn_11_1EA9C(void * __restrict arg0, u32 arg1, s32 * __restrict arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, void * __restrict arg_sp0, s32 arg_sp10, M2C_UNK arg_sp18, f32 arg_sp20, f32 arg_sp28, f32 arg_sp30, f32 arg_sp38, f32 arg_sp40, f32 arg_sp48, f32 arg_sp50, f32 arg_sp58, f32 arg_sp60) {
    void *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 var_f30;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r3_2;
    s32 temp_ret;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u8 *temp_r30;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xC0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, s32 *, -0x34) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x38) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x3C) = (s32) saved_reg_r29;
    temp_r30 = M2C_FIELD(self, void **, 0x10);
    if ((u32) (M2C_FIELD(temp_r30, s32 *, 0) + 0x10000) == -1U) {
        return 0;
    }
    if ((s16) M2C_FIELD(temp_r30, s16 *, 0xDE) <= 0) {
        return 0;
    }
    if (arg1 == 0U) {
        if ((s32) *arg2 == 1) {
            M2C_FIELD(self, s32 *, 8) = 1;
            M2C_FIELD(self, s8 *, 0xC) = 1;
            return 1;
        }
        goto block_86;
    }
    if (arg1 == 1U) {
        temp_r0 = *arg2;
        if (temp_r0 == 2) {
            M2C_FIELD(temp_r30, u16 *, 6) = (u16) (M2C_FIELD(temp_r30, u16 *, 6) | 2);
            return 1;
        }
        if (temp_r0 == 3) {
            temp_f3 = M2C_FIELD(temp_r30, f32 *, 0x128);
            if (lbl_11_rodata_1028 > temp_f3) {
                M2C_FIELD(temp_r30, f32 *, 0x128) = (f32) ((lbl_80385B00 * lbl_11_rodata_102C) + temp_f3);
                ((s32)0);
                if (M2C_FIELD(temp_r30, f32 *, 0x128) == lbl_11_rodata_1028) {
                    M2C_FIELD(temp_r30, f32 *, 0x128) = (f32) lbl_11_rodata_1028;
                    M2C_FIELD(self, s32 *, 8) = 2;
                    M2C_FIELD(self, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
        goto block_86;
    }
    if (arg1 == 2U) {
        temp_r0_2 = *arg2;
        if (temp_r0_2 == 1) {
            M2C_FIELD(temp_r30, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(temp_r30, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(temp_r30, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            if ((u32) M2C_FIELD(temp_r30, u32 *, 0x16C) != 0U) {
                fn_80094B80((s32) (temp_r30 + 0x170), 1, (s32) &lbl_11_rodata_1030, arg3, arg4, arg5, arg6);
            }
            M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) lbl_11_rodata_1034;
            fn_800D335C((u32) &arg_sp18, (u32) (temp_r30 + 0x250), (u32) temp_r30, 0xA9U, 0U, 0U, 0U, 1U, lbl_11_rodata_1028);
            arg_sp10 = M2C_FIELD(temp_r30, s32 *, 0x250);
            arg_sp14 = M2C_FIELD(temp_r30, s32 *, 0x254);
            fn_800D2EF8(&arg_sp10, (s32) (temp_r30 + 0x210));
            return 1;
        }
        if (temp_r0_2 == 3) {
            M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x134) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(temp_r30, f32 *, 0x134) == lbl_11_rodata_1038) {
                M2C_FIELD(self, s32 *, 8) = 3;
                M2C_FIELD(self, s8 *, 0xC) = 1;
            }
            temp_f2 = M2C_FIELD(temp_r30, f32 *, 0x14C);
            if (temp_f2 < fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 4)) {
                ((s32)0);
                if (temp_f2 == lbl_11_rodata_1038) {
                    temp_r3 = fn_8001DB04(0U);
                    if ((temp_r3 != 0) && ((u8) M2C_FIELD(temp_r3, u8 *, 4) != 6)) {
                        M2C_FIELD(self, s32 *, 8) = 6;
                        M2C_FIELD(self, s8 *, 0xC) = 1;
                    }
                }
            }
            return 1;
        }
        goto block_86;
    }
    if (arg1 == 3U) {
        temp_r0_3 = *arg2;
        if (temp_r0_3 == 2) {
            M2C_FIELD(temp_r30, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(temp_r30, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(temp_r30, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            return 1;
        }
        if (temp_r0_3 == 1) {
            temp_f30 = M2C_FIELD(temp_r30, f32 *, 0x160);
            temp_f31 = M2C_FIELD(temp_r30, f32 *, 0x168);
            temp_f29 = (lbl_11_rodata_103C * ((f32) fn_80015AB8(3) / lbl_11_rodata_1040)) + lbl_11_rodata_1028;
            temp_r3_2 = fn_80015AB8(3);
            arg_sp60 = (temp_f29 * fn_8015F068(temp_r3_2)) + temp_f30;
            arg_sp68 = (temp_f29 * fn_8015EFD0(temp_r3_2)) + temp_f31;
            fn_8015E8A8(&arg_sp50, &arg_sp60, temp_r30 + 0x80);
            arg_sp54 = lbl_11_rodata_1038;
            temp_f30_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            fn_8015E904(&arg_sp50, &arg_sp50);
            M2C_FIELD(temp_r30, u32 *, 0x130) = fn_8015F1BC(arg_sp50, arg_sp58, ((s32)0));
            fn_8015E8DC(temp_r30 + 0x140, &arg_sp50, (s32) &lbl_80385AF8);
            M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) (temp_f30_2 * lbl_11_rodata_1044);
            return 1;
        }
        if (temp_r0_3 == 3) {
            M2C_FIELD(temp_r30, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0x130), (s32) (lbl_80385AFC << 8) / 256);
            M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x134) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(temp_r30, f32 *, 0x134) == lbl_11_rodata_1038) {
                M2C_FIELD(self, s32 *, 8) = 2;
                M2C_FIELD(self, s8 *, 0xC) = 1;
            }
            temp_f2_2 = M2C_FIELD(temp_r30, f32 *, 0x14C);
            if (temp_f2_2 < fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 4)) {
                ((s32)0);
                if (temp_f2_2 == lbl_11_rodata_1038) {
                    temp_r3_3 = fn_8001DB04(0U);
                    if ((temp_r3_3 != 0) && ((u8) M2C_FIELD(temp_r3_3, u8 *, 4) != 6)) {
                        M2C_FIELD(self, s32 *, 8) = 6;
                        M2C_FIELD(self, s8 *, 0xC) = 1;
                    }
                }
            }
            return 1;
        }
        goto block_86;
    }
    if (arg1 == 6U) {
        temp_r0_4 = *arg2;
        if (temp_r0_4 == 1) {
            if ((u32) M2C_FIELD(temp_r30, u32 *, 0x16C) != 0U) {
                fn_80094B80((s32) (temp_r30 + 0x170), 2, (s32) &lbl_11_rodata_1030, arg3, arg4, arg5, arg6);
            }
            return 1;
        }
        if (temp_r0_4 == 3) {
            temp_r3_4 = fn_8001DB04(0U);
            if (!temp_r3_4) {
                M2C_FIELD(self, s32 *, 8) = 2;
                M2C_FIELD(self, s8 *, 0xC) = 1;
            } else if ((u8) M2C_FIELD(temp_r3_4, u8 *, 4) == 6) {
                M2C_FIELD(self, s32 *, 8) = 2;
                M2C_FIELD(self, s8 *, 0xC) = 1;
            } else {
                fn_8015E8A8(&arg_sp40, temp_r3_4 + 0x80, temp_r30 + 0x80);
                M2C_FIELD(temp_r30, u32 *, 0x130) = fn_8015F1BC(arg_sp40, arg_sp48, ((s32)0));
                M2C_FIELD(temp_r30, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0x130), (s32) (lbl_80385AFC << 0xA) / 256);
                if ((s32) M2C_FIELD(temp_r30, u8 *, 0x190) == 1) {
                    M2C_FIELD(self, s32 *, 8) = 4;
                    M2C_FIELD(self, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
        goto block_86;
    }
    if (arg1 == 4U) {
        temp_r0_5 = *arg2;
        if (temp_r0_5 == 1) {
            M2C_FIELD(temp_r30, f32 *, 0x134) = fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 1);
            if ((u32) M2C_FIELD(temp_r30, u32 *, 0x16C) != 0U) {
                fn_80094B80((s32) (temp_r30 + 0x170), 3, (s32) &lbl_11_rodata_1030, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
            return 1;
        }
        if (temp_r0_5 == 2) {
            M2C_FIELD(temp_r30, f32 *, 0x15C) = (f32) lbl_11_rodata_103C;
            return 1;
        }
        if (temp_r0_5 == 3) {
            temp_r3_5 = fn_8001DB04(0U);
            if (temp_r3_5 == 0) {
                M2C_FIELD(self, s32 *, 8) = 2;
                M2C_FIELD(self, s8 *, 0xC) = 1;
            } else if ((u8) M2C_FIELD(temp_r3_5, u8 *, 4) == 6) {
                M2C_FIELD(self, s32 *, 8) = 2;
                M2C_FIELD(self, s8 *, 0xC) = 1;
            } else {
                fn_8015E8A8(&arg_sp30, temp_r3_5 + 0x80, temp_r30 + 0x80);
                M2C_FIELD(temp_r30, u32 *, 0x130) = fn_8015F1BC(arg_sp30, arg_sp38, ((s32)0));
                temp_f1 = (lbl_11_rodata_1048 * fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 9)) / lbl_11_rodata_104C;
                temp_ret = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0x130), (s32) (temp_f1 / lbl_80385AF8), temp_f1, lbl_11_rodata_104C);
                M2C_FIELD(temp_r30, s32 *, 0x94) = temp_ret;
                temp_f31_2 = M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0)));
                if ((lbl_11_rodata_1050 + fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 3)) < temp_f31_2) {
                    M2C_FIELD(temp_r30, f32 *, 0x15C) = (f32) lbl_11_rodata_1038;
                }
                temp_f30_3 = lbl_80385AF8;
                arg_sp24 = lbl_11_rodata_1038;
                arg_sp20 = lbl_11_rodata_1038;
                arg_sp28 = (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 0xE, &lbl_11_rodata_1038) / temp_f30_3) / temp_f30_3;
                fn_8015D214((s32) (temp_r30 + 0x40));
                fn_8015EAE8(&arg_sp20, &arg_sp20);
                arg_sp24 = lbl_11_rodata_1038;
                M2C_FIELD(temp_r30, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x140) + arg_sp20);
                temp_f1_2 = M2C_FIELD(temp_r30, f32 *, 0x148);
                M2C_FIELD(temp_r30, f32 *, 0x148) = (f32) (temp_f1_2 + arg_sp28);
                arg_sp20 = M2C_FIELD(temp_r30, f32 *, 0x140);
                arg_sp28 = M2C_FIELD(temp_r30, f32 *, 0x148);
                temp_f30_4 = M2C_BITWISE(f32, fn_80020510(temp_f1_2, ((s32)0)));
                if (temp_f30_4 > (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 5) / lbl_80385AF8)) {
                    fn_8015E8DC(&arg_sp20, &arg_sp20, ((s32)0));
                    M2C_FIELD(temp_r30, f32 *, 0x140) = arg_sp20;
                    M2C_FIELD(temp_r30, f32 *, 0x148) = arg_sp28;
                }
                if (M2C_FIELD(temp_r3_5, f32 *, 0x84) > M2C_FIELD(temp_r30, f32 *, 0x84)) {
                    M2C_FIELD(temp_r30, f32 *, 0x144) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x144) + (lbl_11_rodata_1054 * lbl_80385B08 * lbl_80385B08));
                } else {
                    M2C_FIELD(temp_r30, f32 *, 0x144) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x144) - (lbl_11_rodata_1054 * lbl_80385B08 * lbl_80385B08));
                }
                if ((u8) M2C_FIELD(temp_r3_5, u8 *, 4) == 7) {
                    var_f30 = lbl_11_rodata_1034;
                } else {
                    var_f30 = lbl_11_rodata_1038;
                }
                M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x134) - lbl_80385B08);
                ((s32)0);
                if ((M2C_FIELD(temp_r30, f32 *, 0x134) == lbl_11_rodata_1038) || (((s32)0), ((temp_f31_2 == (var_f30 + fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 3))) != 0))) {
                    M2C_FIELD(self, s32 *, 8) = 7;
                    M2C_FIELD(self, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
        goto block_86;
    }
    if (arg1 == 7U) {
        if ((s32) *arg2 == 1) {
            M2C_FIELD(temp_r30, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x122) | 0x40);
            return 1;
        }
block_86:
        return 0;
    }
    return 0;
}
