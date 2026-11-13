#include "types.h"

f32 fn_11_38D38(s32, M2C_UNK);                      /* extern */
extern M2C_UNK fn_11_416B8();
s32 fn_11_41F98(void *);                            /* extern */
M2C_UNK fn_11_42154(void *, f32 *, f32 *, M2C_UNK); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_F50;
__declspec(section ".data") extern f32 lbl_11_rodata_F5C;
__declspec(section ".data") extern const f32 lbl_11_rodata_F60;
__declspec(section ".data") extern f32 lbl_11_rodata_F64;
__declspec(section ".data") extern f32 lbl_11_rodata_F68;
__declspec(section ".data") extern f32 lbl_11_rodata_F6C;
__declspec(section ".data") extern f32 lbl_11_rodata_F70;
__declspec(section ".data") extern f32 lbl_11_rodata_F74;
__declspec(section ".data") extern f32 lbl_11_rodata_F78;
__declspec(section ".data") extern f32 lbl_11_rodata_F7C;
__declspec(section ".data") extern f32 lbl_11_rodata_F80;
__declspec(section ".data") extern f32 lbl_11_rodata_F84;
__declspec(section ".data") extern f32 lbl_11_rodata_F88;
__declspec(section ".data") extern f32 lbl_11_rodata_F8C;
__declspec(section ".data") extern f32 lbl_11_rodata_F90;
__declspec(section ".data") extern f32 lbl_11_rodata_F94;
__declspec(section ".data") extern f32 lbl_11_rodata_F98;
__declspec(section ".data") extern f32 lbl_11_rodata_F9C;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_spD4;
    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp64;
    extern M2C_UNK arg_spA4;
    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp44;
s32 fn_11_1B6D0(void *arg0, u32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, void *arg_sp0, s32 arg_sp10, f32 arg_sp20, f32 arg_sp24, M2C_UNK arg_sp30, f32 arg_sp34, f32 arg_sp40, f32 arg_sp50, f32 arg_sp58, f32 arg_sp60, f32 arg_sp68, f32 arg_sp70, f32 arg_sp78, M2C_UNK arg_sp80, f32 arg_sp90, f32 arg_sp98, f32 arg_spA0, f32 arg_spA8, f32 arg_spB0, f32 arg_spB8, f32 arg_spC0, f32 arg_spC8, f32 arg_spD0, f32 arg_spD8, M2C_UNK arg_spE0, M2C_UNK arg_sp120) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f31;
    s32 temp_cr0_eq;
    s32 temp_r0;
    s32 temp_r0_10;
    s32 temp_r0_11;
    s32 temp_r0_12;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r5;
    u16 temp_r3_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u8 *temp_r31;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x190 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x1C) = (s32) saved_reg_r29;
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
        goto block_198;
    }
    if (arg1 == 1U) {
        temp_r0 = *arg2;
        if (temp_r0 == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 1, (s32) &lbl_11_rodata_F5C, arg3, arg4, arg5, arg6);
            }
            return 1;
        }
        if (!(temp_r0 == 2)) {
                return 1;
            }
                M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 2);
                return 1;
                }
                if (temp_r0 == 3) {
                temp_f3 = M2C_FIELD(temp_r31, f32 *, 0x128);
                if (temp_f3 < lbl_11_rodata_F60) {
                M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) ((lbl_80385B00 * lbl_11_rodata_F64) + temp_f3);
                ((s32)0);
                if (M2C_FIELD(temp_r31, f32 *, 0x128) == lbl_11_rodata_F60) {
                M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) lbl_11_rodata_F60;
                }
                }
                if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x800) {
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
        }
        goto block_198;
    }
    if (arg1 == 2U) {
        temp_r0_2 = *arg2;
        if (temp_r0_2 == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0x16, (s32) &lbl_11_rodata_F5C, arg3, arg4, arg5, arg6);
            }
            return 1;
        }
        if (temp_r0_2 == 3) {
            temp_f3_2 = M2C_FIELD(temp_r31, f32 *, 0x128);
            if (temp_f3_2 < lbl_11_rodata_F60) {
                M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) ((lbl_80385B00 * lbl_11_rodata_F64) + temp_f3_2);
                if (M2C_FIELD(temp_r31, f32 *, 0x128) > lbl_11_rodata_F60) {
                    M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) lbl_11_rodata_F60;
                }
            }
            if ((s32) M2C_FIELD(temp_r31, u8 *, 0x17C) == 1) {
                M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) lbl_11_rodata_F60;
                M2C_FIELD(arg0, s32 *, 8) = 4;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 3U) {
        temp_r0_3 = *arg2;
        if (temp_r0_3 == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 1, (s32) &lbl_11_rodata_F5C, arg3, arg4, arg5, arg6);
            }
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) ((lbl_11_rodata_F6C * ((f32) fn_80015AB8(3) / lbl_11_rodata_F70)) + lbl_11_rodata_F68);
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_F74;
            return 1;
        }
        if (temp_r0_3 == 3) {
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                M2C_FIELD(arg0, s32 *, 8) = 4;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            temp_f2 = M2C_FIELD(temp_r31, f32 *, 0x14C);
            if (temp_f2 < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4)) {
                ((s32)0);
                if (temp_f2 == lbl_11_rodata_F74) {
                    M2C_FIELD(arg0, s32 *, 8) = 8;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 4U) {
        if ((s32) *arg2 == 3) {
            M2C_FIELD(temp_r31, s32 *, 0x130) = fn_80015AB8(3);
            M2C_FIELD(arg0, s32 *, 8) = 5;
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 5U) {
        temp_r0_4 = *arg2;
        if (temp_r0_4 == 1) {
            if ((s32) (u16) (M2C_FIELD(temp_r31, s32 *, 0x130) - M2C_FIELD(temp_r31, s32 *, 0x94)) < 0x8000) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0xB, (s32) &lbl_11_rodata_F5C, arg3, arg4, arg5, arg6);
            } else {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0xC, (s32) &lbl_11_rodata_F5C, arg3, arg4, arg5, arg6);
            }
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_F74;
            return 1;
        }
        if (temp_r0_4 == 3) {
            M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (lbl_80385AFC << 8) / 256);
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0x94) == (s32) M2C_FIELD(temp_r31, s32 *, 0x130)) {
                if (((f32) fn_80015AB8(3) / lbl_11_rodata_F70) < lbl_11_rodata_F78) {
                    M2C_FIELD(arg0, s32 *, 8) = 3;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                } else {
                    M2C_FIELD(arg0, s32 *, 8) = 6;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            temp_f2_2 = M2C_FIELD(temp_r31, f32 *, 0x14C);
            if (temp_f2_2 < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4)) {
                ((s32)0);
                if (temp_f2_2 == lbl_11_rodata_F74) {
                    M2C_FIELD(arg0, s32 *, 8) = 8;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x200) {
                M2C_FIELD(arg0, s32 *, 8) = 8;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 6U) {
        temp_r0_5 = *arg2;
        if (temp_r0_5 == 1) {
            fn_80094B80((s32) (temp_r31 + 0x15C), 2, (s32) &lbl_11_rodata_F5C, arg3, arg4, arg5, arg6);
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) ((lbl_11_rodata_F68 * ((f32) fn_80015AB8(3) / lbl_11_rodata_F70)) + lbl_11_rodata_F60);
            return 1;
        }
        if (temp_r0_5 == 3) {
            arg_spD4 = lbl_11_rodata_F74;
            arg_spD0 = lbl_11_rodata_F74;
            arg_spD8 = lbl_11_rodata_F60 / lbl_80385AF8;
            fn_8015D214((s32) (temp_r31 + 0x40));
            fn_8015EAE8(&arg_spD0, &arg_spD0);
            M2C_FIELD(temp_r31, f32 *, 0x140) = arg_spD0;
            M2C_FIELD(temp_r31, f32 *, 0x148) = arg_spD8;
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                if (((f32) fn_80015AB8(3) / lbl_11_rodata_F70) < lbl_11_rodata_F78) {
                    M2C_FIELD(arg0, s32 *, 8) = 3;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                } else {
                    M2C_FIELD(arg0, s32 *, 8) = 4;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            temp_f2_3 = M2C_FIELD(temp_r31, f32 *, 0x14C);
            if (temp_f2_3 < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4)) {
                ((s32)0);
                if (temp_f2_3 == lbl_11_rodata_F74) {
                    M2C_FIELD(arg0, s32 *, 8) = 8;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x200) {
                M2C_FIELD(arg0, s32 *, 8) = 8;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 7U) {
        temp_r0_6 = *arg2;
        if (temp_r0_6 == 1) {
            M2C_FIELD(temp_r31, f32 *, 0x13C) = (f32) lbl_11_rodata_F68;
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F74;
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0x11, (s32) &lbl_11_rodata_F5C, arg3, arg4, arg5, arg6);
            }
            return 1;
        }
        if (temp_r0_6 == 3) {
            temp_r3 = fn_8001DBB8(0U);
            if (temp_r3 == 0) {
                M2C_FIELD(arg0, s32 *, 8) = 1;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else {
                fn_8015E8A8(&arg_spC0, temp_r3 + 0x80, temp_r31 + 0x80);
                ((s32)0);
                if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                    ((s32)0);
                    if (M2C_FIELD(temp_r31, f32 *, 0x13C) == lbl_11_rodata_F60) {
                        temp_r29 = fn_80015AB8(3) & 0x7FFF;
                        M2C_FIELD(temp_r31, s32 *, 0x130) = (s32) (u16) ((temp_r29 + fn_8015F1BC(arg_spC0, arg_spC8, ((s32)0))) - 0x4000);
                    } else {
                        temp_r29_2 = fn_80015AB8(3) & 0x7FFF;
                        M2C_FIELD(temp_r31, s32 *, 0x130) = (s32) (u16) (temp_r29_2 + fn_8015F1BC(arg_spC0, arg_spC8, ((s32)0)) + 0x4000);
                    }
                    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F60;
                    M2C_FIELD(temp_r31, f32 *, 0x13C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x13C) - lbl_11_rodata_F60);
                    ((s32)0);
                    if (M2C_FIELD(temp_r31, f32 *, 0x13C) == lbl_11_rodata_F74) {
                        M2C_FIELD(arg0, s32 *, 8) = 8;
                        M2C_FIELD(arg0, s8 *, 0xC) = 1;
                    }
                }
                M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (lbl_80385AFC << 8) / 256);
                M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (lbl_80385B08 * (lbl_11_rodata_F7C * fn_8015F068(M2C_FIELD(temp_r31, s32 *, 0x94))));
                M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) (lbl_80385B08 * (lbl_11_rodata_F7C * fn_8015EFD0(M2C_FIELD(temp_r31, s32 *, 0x94))));
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - lbl_80385B08);
                if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x200) {
                    M2C_FIELD(arg0, s32 *, 8) = 0xB;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 8U) {
        temp_r0_7 = *arg2;
        if (temp_r0_7 == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0x11, (s32) &lbl_11_rodata_F5C, arg3, arg4, arg5, arg6);
            }
            M2C_FIELD(temp_r31, f32 *, 0x138) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F74;
            return 1;
        }
        if (temp_r0_7 == 3) {
            temp_r3_2 = fn_8001DBB8(0U);
            if (temp_r3_2 == 0) {
                M2C_FIELD(arg0, s32 *, 8) = 1;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else {
                fn_8015E8A8(&arg_spB0, temp_r3_2 + 0x80, temp_r31 + 0x80);
                ((s32)0);
                if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                    M2C_FIELD(temp_r31, s32 *, 0x130) = fn_8015F1BC(arg_spB0, arg_spB8, ((s32)0));
                    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F60;
                    ((s32)0);
                    if ((M2C_FIELD(temp_r31, f32 *, 0x14C) == lbl_11_rodata_F74) && (M2C_FIELD(temp_r31, f32 *, 0x14C) < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 3)) && (fn_11_41F98(temp_r31 + 0x80) == 1)) {
                        M2C_FIELD(arg0, s32 *, 8) = 0xB;
                        M2C_FIELD(arg0, s8 *, 0xC) = 1;
                    }
                }
                M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (lbl_80385AFC << 8) / 256);
                M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (lbl_80385B08 * (lbl_11_rodata_F7C * fn_8015F068(M2C_FIELD(temp_r31, s32 *, 0x94))));
                M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) (lbl_80385B08 * (lbl_11_rodata_F7C * fn_8015EFD0(M2C_FIELD(temp_r31, s32 *, 0x94))));
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - lbl_80385B08);
                if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x200) {
                    M2C_FIELD(arg0, s32 *, 8) = 0xB;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
                temp_r3_3 = M2C_FIELD(temp_r31, u16 *, 0x122);
                if (temp_r3_3 & 0x400) {
                    M2C_FIELD(arg0, s32 *, 8) = 7;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                } else if (temp_r3_3 & 0x80) {
                    M2C_FIELD(temp_r31, f32 *, 0x138) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x138) + lbl_80385B08);
                    ((s32)0);
                    if (M2C_FIELD(temp_r31, f32 *, 0x138) == lbl_11_rodata_F80) {
                        M2C_FIELD(arg0, s32 *, 8) = 7;
                        M2C_FIELD(arg0, s8 *, 0xC) = 1;
                    }
                } else {
                    M2C_FIELD(temp_r31, f32 *, 0x138) = (f32) lbl_11_rodata_F74;
                }
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 9U) {
        temp_r0_8 = *arg2;
        if (temp_r0_8 == 1) {
            M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) | 1);
            return 1;
        }
        if (temp_r0_8 == 3) {
            temp_r3_4 = fn_8001DBB8(0U);
            if (temp_r3_4 == 0) {
                M2C_FIELD(arg0, s32 *, 8) = 1;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else if (!(M2C_FIELD(temp_r31, u16 *, 0x122) & 1)) {
                fn_8015E8A8(&arg_sp90, temp_r3_4 + 0x80, temp_r31 + 0x80);
                temp_f31 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), fn_8015F1BC(arg_sp90, arg_sp98, ((s32)0)), (s32) (lbl_80385AFC << 8) / 256);
                arg_spA4 = lbl_11_rodata_F74;
                arg_spA0 = lbl_11_rodata_F74;
                arg_spA8 = (fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5) / lbl_80385AF8) * lbl_11_rodata_F84;
                fn_8015D1C4();
                fn_8015D840(((s32)0), ((s32)0), ((s32)0));
                temp_ret = fn_8015D484(M2C_FIELD(temp_r31, s32 *, 0x130) + M2C_FIELD(temp_r31, s32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_ret_2 = fn_8015D2A4(M2C_FIELD(temp_r31, u32 *, 0x90), (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D660(M2C_FIELD(temp_r31, u32 *, 0x98), (u32) (u64) temp_ret_2, ((s32)0), M2C_BITWISE(f32, temp_ret_2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D25C(&arg_sp120);
                fn_8015EAE8(&arg_spA0, &arg_spA0);
                M2C_FIELD(temp_r31, f32 *, 0x140) = arg_spA0;
                M2C_FIELD(temp_r31, f32 *, 0x148) = arg_spA8;
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                    M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) | 1);
                    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F74;
                    if (temp_f31 > fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4)) {
                        M2C_FIELD(arg0, s32 *, 8) = 3;
                        M2C_FIELD(arg0, s8 *, 0xC) = 1;
                    } else {
                        temp_f2_4 = M2C_FIELD(temp_r31, f32 *, 0x14C);
                        if ((temp_f2_4 > fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 3)) && (((s32)0), ((temp_f2_4 == lbl_11_rodata_F74) != 0))) {
                            M2C_FIELD(arg0, s32 *, 8) = 8;
                            M2C_FIELD(arg0, s8 *, 0xC) = 1;
                        } else {
                            fn_80015AB8(3);
                            if ((((u32) ((s32)0) >> 0x1FU) == 0) && (fn_11_41F98(temp_r31 + 0x80) == 1)) {
                                M2C_FIELD(arg0, s32 *, 8) = 0xB;
                                M2C_FIELD(arg0, s8 *, 0xC) = 1;
                            }
                        }
                    }
                }
            } else {
                fn_8015E8A8(&arg_sp80, temp_r3_4 + 0x80, temp_r31 + 0x80);
                temp_f31_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (lbl_11_rodata_F78 + ((f32) fn_80015AB8(3) / lbl_11_rodata_F70));
                M2C_FIELD(temp_r31, s32 *, 0x130) = 0xC000;
                if ((((f32) fn_80015AB8(3) / lbl_11_rodata_F70) < lbl_11_rodata_F84) && (temp_f31_2 < lbl_11_rodata_F7C)) {
                    M2C_FIELD(arg0, s32 *, 8) = 0xA;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                } else if (fn_80015AB8(3) & 1) {
                    fn_80094B80((s32) (temp_r31 + 0x15C), 5, (s32) &lbl_11_rodata_F5C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else {
                    M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) -M2C_FIELD(temp_r31, f32 *, 0x140);
                    M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) -M2C_FIELD(temp_r31, f32 *, 0x148);
                    temp_r5 = M2C_FIELD(temp_r31, s32 *, 0x130);
                    M2C_FIELD(temp_r31, s32 *, 0x130) = (s32) (u16) (temp_r5 + 0x8000);
                    fn_80094B80((s32) (temp_r31 + 0x15C), 4, temp_r5 + 0x10000, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
                M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) & 0xFFFE);
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 0xAU) {
        temp_r0_9 = *arg2;
        if (temp_r0_9 == 1) {
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (lbl_11_rodata_F78 + ((f32) fn_80015AB8(3) / lbl_11_rodata_F70));
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 3, (s32) &lbl_11_rodata_F5C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
            return 1;
        }
        if (temp_r0_9 == 3) {
            temp_r3_5 = fn_8001DBB8(0U);
            if (temp_r3_5 == 0) {
                M2C_FIELD(arg0, s32 *, 8) = 3;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else {
                fn_8015E8A8(&arg_sp70, temp_r3_5 + 0x80, temp_r31 + 0x80);
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                    M2C_FIELD(arg0, s32 *, 8) = 9;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
                M2C_FIELD(temp_r31, s32 *, 0x130) = fn_8015F1BC(arg_sp70, arg_sp78, ((s32)0));
                M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (lbl_80385AFC << 8) / 256);
                arg_sp64 = lbl_11_rodata_F74;
                arg_sp60 = lbl_11_rodata_F74;
                arg_sp68 = (fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5) / lbl_80385AF8) * lbl_11_rodata_F84;
                fn_8015D1C4();
                fn_8015D840(((s32)0), ((s32)0), ((s32)0));
                temp_ret_3 = fn_8015D484(M2C_FIELD(temp_r31, s32 *, 0x94) + 0x8000, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_ret_4 = fn_8015D2A4(M2C_FIELD(temp_r31, u32 *, 0x90), (u32) (u64) temp_ret_3, ((s32)0), M2C_BITWISE(f32, temp_ret_3), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D660(M2C_FIELD(temp_r31, u32 *, 0x98), (u32) (u64) temp_ret_4, ((s32)0), M2C_BITWISE(f32, temp_ret_4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D25C(&arg_spE0);
                fn_8015EAE8(&arg_sp60, &arg_sp60);
                M2C_FIELD(temp_r31, f32 *, 0x140) = arg_sp60;
                M2C_FIELD(temp_r31, f32 *, 0x148) = arg_sp68;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 0xBU) {
        temp_r0_10 = *arg2;
        if (temp_r0_10 == 1) {
            temp_r6 = fn_8001DB04(0U);
            temp_cr0_eq = temp_r6 == 0;
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F84;
            if (temp_cr0_eq != 0) {
                M2C_FIELD(arg0, s32 *, 8) = 3;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else {
                fn_8015E8A8(&arg_sp50, temp_r6 + 0x80, temp_r31 + 0x80);
                M2C_FIELD(temp_r31, s32 *, 0x130) = (s32) fn_8015F1BC(arg_sp50, arg_sp58, ((s32)0));
                if (((f32) fn_80015AB8(3) / lbl_11_rodata_F70) < lbl_11_rodata_F88) {
                    M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) | 0x1000);
                    if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                        fn_80094B80((s32) (temp_r31 + 0x15C), 0xF, (s32) &lbl_11_rodata_F5C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                } else if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                    fn_80094B80((s32) (temp_r31 + 0x15C), 0xD, (s32) &lbl_11_rodata_F5C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
            }
            return 1;
        }
        if (temp_r0_10 == 3) {
            temp_f1 = (lbl_11_rodata_F8C * fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 9)) / lbl_11_rodata_F90;
            M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (temp_f1 / lbl_80385AF8), temp_f1, lbl_11_rodata_F90);
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                M2C_FIELD(arg0, s32 *, 8) = 0xC;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 0xCU) {
        temp_r0_11 = *arg2;
        if (temp_r0_11 == 1) {
            temp_r3_6 = fn_8001DB04(0U);
            if (temp_r3_6 == 0) {
                M2C_FIELD(arg0, s32 *, 8) = 1;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else {
                arg_sp40 = fn_8015F068(M2C_FIELD(temp_r31, s32 *, 0x94));
                arg_sp48 = fn_8015EFD0(M2C_FIELD(temp_r31, s32 *, 0x94));
                arg_sp20 = M2C_FIELD(temp_r3_6, f32 *, 0x80);
                temp_f1_2 = M2C_FIELD(temp_r3_6, f32 *, 0x84);
                arg_sp24 = temp_f1_2;
                arg_sp28 = M2C_FIELD(temp_r3_6, f32 *, 0x88);
                arg_sp24 = temp_f1_2 - lbl_11_rodata_F94;
                fn_8015E8A8(&arg_sp30, &arg_sp20, temp_r31 + 0x80);
                temp_f1_3 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                if (lbl_11_rodata_F74 != temp_f1_3) {
                    arg_sp44 = arg_sp34 / temp_f1_3;
                } else {
                    arg_sp44 = lbl_11_rodata_F74;
                }
                arg_sp20 = M2C_FIELD(temp_r31, f32 *, 0x80);
                arg_sp24 = M2C_FIELD(temp_r31, f32 *, 0x84);
                arg_sp28 = M2C_FIELD(temp_r31, f32 *, 0x88);
                if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x1000) {
                    var_f31 = lbl_11_rodata_F98;
                    if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                        fn_80094B80((s32) (temp_r31 + 0x15C), 0x13, (s32) &lbl_11_rodata_F5C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                } else {
                    var_f31 = lbl_11_rodata_F9C;
                    if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                        fn_80094B80((s32) (temp_r31 + 0x15C), 0x12, (s32) &lbl_11_rodata_F5C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                }
                arg_sp24 += var_f31;
                fn_11_42154(temp_r31, &arg_sp20, &arg_sp40, 0x5E);
                arg_sp14 = M2C_FIELD(&lbl_11_rodata_F50, f32 *, 4);
                arg_sp10 = M2C_FIELD(&lbl_11_rodata_F50, s32 *, 0);
                arg_sp18 = M2C_FIELD(&lbl_11_rodata_F50, s32 *, 8);
                arg_sp14 = var_f31;
                fn_800CF3D0((u32) temp_r31, 0x5EU, (u32) (temp_r31 + 0x40), (u32) &arg_sp10, 1U, lbl_11_rodata_F9C);
            }
            return 1;
        }
        if (temp_r0_11 == 3) {
            if ((s32) M2C_FIELD(temp_r31, u8 *, 0x17C) == 1) {
                M2C_FIELD(arg0, s32 *, 8) = 0xD;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == 0xDU) {
        temp_r0_12 = *arg2;
        if (temp_r0_12 == 2) {
            if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x1000) {
                if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                    fn_80094B80((s32) (temp_r31 + 0x15C), 0x14, (s32) &lbl_11_rodata_F5C, arg3, arg4, arg5, arg6);
                }
            } else {
                M2C_FIELD(arg0, s32 *, 8) = 9;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) & 0xFFFFEFFF);
            return 1;
        }
        if (temp_r0_12 == 3) {
            if ((s32) M2C_FIELD(temp_r31, u8 *, 0x17C) == 1) {
                M2C_FIELD(arg0, s32 *, 8) = 9;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            return 1;
        }
block_198:
        return 0;
    }
    return 0;
}
