#include "types.h"

f32 fn_11_38D38(s32, M2C_UNK);                      /* extern */
s32 fn_11_416B8(s32, u32, s32);                     /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1000;
__declspec(section ".data") extern f32 lbl_11_rodata_FD0;
__declspec(section ".data") extern const f32 lbl_11_rodata_FD4;
__declspec(section ".data") extern f32 lbl_11_rodata_FD8;
__declspec(section ".data") extern f32 lbl_11_rodata_FDC;
__declspec(section ".data") extern f32 lbl_11_rodata_FE0;
__declspec(section ".data") extern f32 lbl_11_rodata_FE4;
__declspec(section ".data") extern f32 lbl_11_rodata_FE8;
__declspec(section ".data") extern f32 lbl_11_rodata_FEC;
__declspec(section ".data") extern const f32 lbl_11_rodata_FF0;
__declspec(section ".data") extern f32 lbl_11_rodata_FF4;
__declspec(section ".data") extern f32 lbl_11_rodata_FF8;
__declspec(section ".data") extern f32 lbl_11_rodata_FFC;
extern M2C_UNK lbl_802A2B50;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp34;
s32 fn_11_1D6D0(void *arg0, u32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, void *arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp20, f32 arg_sp28, M2C_UNK arg_sp30, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, M2C_UNK arg_sp50) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u8 *temp_r31;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xB0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x28) = (s32) saved_reg_r30;
    temp_r31 = M2C_FIELD(arg0, void **, 0x10);
    if ((u32) (M2C_FIELD(temp_r31, s32 *, 0) + 0x10000) == -1U) {
        return 0;
    }
    if (M2C_FIELD(temp_r31, s16 *, 0xDE) <= 0) {
        return 0;
    }
    if (arg1 == 0U) {
        if ((s32) *arg2 == 1) {
            M2C_FIELD(arg0, s32 *, 8) = 1;
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            return 1;
        }
        goto block_79;
    }
    if (arg1 == 1U) {
        temp_r0 = *arg2;
        if (temp_r0 == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x188) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x18C), 1, (s32) &lbl_11_rodata_FD0, arg3, arg4, arg5, arg6);
            }
            return 1;
        }
        if (temp_r0 == 2) {
            M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) lbl_11_rodata_FD4;
            M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 2);
            return 1;
        }
        if (temp_r0 == 3) {
            temp_f3 = M2C_FIELD(temp_r31, f32 *, 0x124);
            if (temp_f3 < lbl_11_rodata_FD8) {
                M2C_FIELD(temp_r31, f32 *, 0x124) = (f32) ((lbl_80385B00 * lbl_11_rodata_FDC) + temp_f3);
                ((s32)0);
                if (M2C_FIELD(temp_r31, f32 *, 0x124) == lbl_11_rodata_FD8) {
                    M2C_FIELD(temp_r31, f32 *, 0x124) = (f32) lbl_11_rodata_FD8;
                    M2C_FIELD(arg0, s32 *, 8) = 4;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
        goto block_79;
    }
    if (arg1 == 4U) {
        temp_r0_2 = *arg2;
        if (temp_r0_2 == 1) {
            M2C_FIELD(temp_r31, f32 *, 0x184) = (f32) lbl_11_rodata_FD4;
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
            M2C_FIELD(temp_r31, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            return 1;
        }
        if (temp_r0_2 == 3) {
            temp_r3 = fn_8001DB04(0U);
            if (temp_r3 != 0) {
                fn_8015E8A8(&arg_sp50, temp_r3 + 0x80, temp_r31 + 0x80);
                temp_f30 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                if (temp_f30 < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4)) {
                    M2C_FIELD(arg0, s32 *, 8) = 2;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
        goto block_79;
    }
    if (arg1 == 2U) {
        if ((s32) *arg2 == 3) {
            temp_r3_2 = fn_8001DB04(0U);
            if (temp_r3_2 != 0) {
                fn_8015E8A8(&arg_sp40, temp_r3_2 + 0x80, temp_r31 + 0x80);
                temp_f31 = M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0)));
                temp_f30_2 = lbl_80385AF8;
                fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 0xE);
                fn_8015E8DC(&arg_sp40, &arg_sp40, ((s32)0));
                M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x140) + arg_sp40);
                M2C_FIELD(temp_r31, f32 *, 0x144) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x144) + arg_sp44);
                temp_f1 = M2C_FIELD(temp_r31, f32 *, 0x148);
                M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) (temp_f1 + arg_sp48);
                var_f30 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, ((s32)0), ((s32)0), ((s32)0)));
                fn_8015E904(&arg_sp40, temp_r31 + 0x140);
                M2C_FIELD(temp_r31, u32 *, 0x17C) = fn_8015F1BC(arg_sp40, arg_sp48, ((s32)0));
                temp_f1_2 = fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 6) / lbl_80385AF8;
                if (var_f30 > temp_f1_2) {
                    var_f30 = temp_f1_2;
                    fn_8015E8DC(temp_r31 + 0x140, &arg_sp40, ((s32)0));
                }
                M2C_FIELD(temp_r31, f32 *, 0x184) = var_f30;
                M2C_FIELD(temp_r31, s32 *, 0x180) = (s32) ((lbl_11_rodata_FE0 * M2C_FIELD(temp_r31, f32 *, 0x184) * lbl_11_rodata_FE4 * (f32) lbl_80385AFC * lbl_11_rodata_FE8) + (f32) M2C_FIELD(temp_r31, s32 *, 0x180));
                M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x130) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(temp_r31, f32 *, 0x130) == lbl_11_rodata_FD4) {
                    M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) lbl_11_rodata_FD4;
                }
                if ((temp_f31 < lbl_11_rodata_FEC) && (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x80) && (lbl_11_rodata_FD4 == M2C_FIELD(temp_r31, f32 *, 0x130))) {
                    M2C_FIELD(arg0, s32 *, 8) = 5;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            } else {
                M2C_FIELD(arg0, s32 *, 8) = 4;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            fn_8015E8A8(&arg_sp30, temp_r31 + 0x170, temp_r31 + 0x80);
            arg_sp34 = lbl_11_rodata_FD4;
            temp_f31_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            temp_f30_3 = fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5);
            ((s32)0);
            if (temp_f31_2 == (fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4) + temp_f30_3)) {
                M2C_FIELD(arg0, s32 *, 8) = 3;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            return 1;
        }
        goto block_79;
    }
    if (arg1 == 5U) {
        temp_r0_3 = *arg2;
        if (temp_r0_3 == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x188) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x18C), 1, (s32) &lbl_11_rodata_FD0, arg3, arg4, arg5, arg6);
            }
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) lbl_11_rodata_FD4;
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_FD4;
            M2C_FIELD(temp_r31, f32 *, 0x184) = (f32) lbl_11_rodata_FD4;
            M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) lbl_11_rodata_FF0;
            return 1;
        }
        if (temp_r0_3 == 3) {
            temp_r3_3 = fn_8001DB04(0U);
            if (temp_r3_3 != 0) {
                fn_8015E8A8(&arg_sp20, temp_r3_3 + 0x80, temp_r31 + 0x80);
                M2C_FIELD(temp_r31, u32 *, 0x12C) = fn_8015F1BC(arg_sp20, arg_sp28, ((s32)0));
                M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, u32 *, 0x12C), (s32) (lbl_80385AFC << 0xB) / 256);
                M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x130) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(temp_r31, f32 *, 0x130) == lbl_11_rodata_FD4) {
                    M2C_FIELD(arg0, s32 *, 8) = 6;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            } else {
                M2C_FIELD(arg0, s32 *, 8) = 3;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            return 1;
        }
        goto block_79;
    }
    if (arg1 == 6U) {
        temp_r0_4 = *arg2;
        if (temp_r0_4 == 1) {
            M2C_FIELD(temp_r31, f32 *, 0x144) = (f32) (lbl_11_rodata_FF4 * lbl_80385B08);
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (lbl_80385B08 * (lbl_11_rodata_FF8 * fn_8015F068(M2C_FIELD(temp_r31, s32 *, 0x94))));
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) (lbl_80385B08 * (lbl_11_rodata_FF8 * fn_8015EFD0(M2C_FIELD(temp_r31, s32 *, 0x94))));
            fn_80026310((u32) temp_r31, 5U, (u32) (temp_r31 + 0x80), 0x4CU, ((s32)0), ((s32)0));
            M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) lbl_11_rodata_FFC;
            return 1;
        }
        if (temp_r0_4 == 2) {
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) lbl_11_rodata_FD4;
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_FD4;
            return 1;
        }
        if (temp_r0_4 == 3) {
            M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x130) - lbl_80385B08);
            ((s32)0);
            if ((M2C_FIELD(temp_r31, f32 *, 0x130) == lbl_11_rodata_FD4) && (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x80)) {
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
                M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) lbl_11_rodata_FD8;
            }
            return 1;
        }
        goto block_79;
    }
    if (arg1 == 3U) {
        if ((s32) *arg2 == 3) {
            fn_8015E8A8(&arg_sp10, temp_r31 + 0x170, temp_r31 + 0x80);
            arg_sp14 = lbl_11_rodata_FD4;
            if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) < lbl_11_rodata_FD8) {
                M2C_FIELD(arg0, s32 *, 8) = 4;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            fn_8015E904(&arg_sp10, &arg_sp10);
            fn_8015E8DC(&arg_sp10, &arg_sp10, (s32) &lbl_11_rodata_1000);
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x140) + arg_sp10);
            M2C_FIELD(temp_r31, f32 *, 0x144) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x144) + arg_sp14);
            temp_f1_3 = M2C_FIELD(temp_r31, f32 *, 0x148);
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) (temp_f1_3 + arg_sp18);
            var_f31 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1_3, ((s32)0), ((s32)0), ((s32)0)));
            fn_8015E904(&arg_sp10, temp_r31 + 0x140);
            M2C_FIELD(temp_r31, u32 *, 0x17C) = fn_8015F1BC(arg_sp10, arg_sp18, ((s32)0));
            temp_f1_4 = lbl_11_rodata_FF8 * lbl_80385B08;
            if (var_f31 > temp_f1_4) {
                var_f31 = temp_f1_4;
                fn_8015E8DC(temp_r31 + 0x140, &arg_sp10, (s32) &lbl_11_rodata_FF8);
            }
            M2C_FIELD(temp_r31, f32 *, 0x184) = var_f31;
            M2C_FIELD(temp_r31, s32 *, 0x180) = (s32) ((lbl_11_rodata_FE0 * M2C_FIELD(temp_r31, f32 *, 0x184) * lbl_11_rodata_FE4 * (f32) lbl_80385AFC * lbl_11_rodata_FE8) + (f32) M2C_FIELD(temp_r31, s32 *, 0x180));
            M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x130) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(temp_r31, f32 *, 0x130) == lbl_11_rodata_FD4) {
                M2C_FIELD(temp_r31, f32 *, 0x130) = (f32) lbl_11_rodata_FD4;
            }
            temp_f30_4 = fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5);
            if (var_f31 < (fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4) + temp_f30_4)) {
                /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_4 = fn_8001DB04(0U);
                if (temp_r3_4 != 0) {
                    fn_8015E8A8(&arg_sp10, temp_r3_4 + 0x80, temp_r31 + 0x80);
                    if ((M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0))) < lbl_11_rodata_FEC) && (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x80) && (lbl_11_rodata_FD4 == M2C_FIELD(temp_r31, f32 *, 0x130))) {
                        M2C_FIELD(arg0, s32 *, 8) = 5;
                        M2C_FIELD(arg0, s8 *, 0xC) = 1;
                    }
                }
            }
            return 1;
        }
block_79:
        return 0;
    }
    return 0;
}
