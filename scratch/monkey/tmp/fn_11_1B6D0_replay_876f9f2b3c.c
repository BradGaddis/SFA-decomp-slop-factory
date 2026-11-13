#include "types.h"

typedef struct S_fn_11_1B6D0_0 {
    f32 f_000;
    u8 pad_004[0x4];
    s32 f_008;
    u8 f_00C;
    u8 pad_00D[0x3];
    u8 * f_010;
} S_fn_11_1B6D0_0;
typedef struct S_fn_11_1B6D0_1 {
    f32 f_000;
} S_fn_11_1B6D0_1;
typedef struct S_fn_11_1B6D0_2 {
    f32 f_000;
} S_fn_11_1B6D0_2;
extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(u32);
extern f32 fn_11_38D38(u32, s32);
extern f64 fn_8015ECE4(s32);
extern s32 fn_11_416B8(s32, s32, s32);
extern s32 fn_11_41F98(s32);
extern s32 fn_80015AB8(s32);
extern u8 * fn_8001DB04(s32);
extern u8 * fn_8001DBB8(s32);
extern s32 fn_8015F1BC(s32, f32, f32);
extern void fn_11_42154(s32, s32, s32, s32);
extern void fn_80094B80(s32, s32, s32, f32);
extern void fn_800CF3D0(s32, s32, s32, s32, s32, s32, s32, f32);
extern void fn_8015D1C4(s32, s32);
extern void fn_8015D214(s32, s32, s32);
extern void fn_8015D25C(void *);
extern void fn_8015D2A4(s32);
extern void fn_8015D484(s32);
extern void fn_8015D660(s32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015E8A8(void *, void *, void *);
extern void fn_8015EAE8(void *, void *);
extern const f32 lbl_11_rodata_F5C;
extern const f32 lbl_11_rodata_F60;
extern const f32 lbl_11_rodata_F64;
extern const f32 lbl_11_rodata_F68;
extern const f32 lbl_11_rodata_F74;
extern const f32 lbl_11_rodata_F78;
extern const f32 lbl_11_rodata_F7C;
extern const f32 lbl_11_rodata_F80;
extern const f32 lbl_11_rodata_F84;
extern const f32 lbl_11_rodata_F88;
extern const f32 lbl_11_rodata_F90;
extern const f32 lbl_11_rodata_F98;
extern const f32 lbl_11_rodata_F9C;
extern const f64 lbl_11_rodata_FA0;
extern u8 lbl_11_rodata_F50[];
extern u8 lbl_11_rodata_F6C[];
extern u8 lbl_11_rodata_F70[];
extern u8 lbl_11_rodata_F8C[];
extern u8 lbl_11_rodata_F94[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];

s32 fn_11_1B6D0(S_fn_11_1B6D0_0 *__restrict arg0, S_fn_11_1B6D0_1 *__restrict arg1, S_fn_11_1B6D0_2 *__restrict arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    u8 sp_frame[0x100] __attribute__((aligned(16)));
    const f32 *var_r3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_r0;
    f32 temp_r0_10;
    f32 temp_r0_11;
    f32 temp_r0_12;
    f32 temp_r0_2;
    f32 temp_r0_3;
    f32 temp_r0_4;
    f32 temp_r0_5;
    f32 temp_r0_6;
    f32 temp_r0_7;
    f32 temp_r0_8;
    f32 temp_r0_9;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f31;
    f64 temp_f31;
    f64 temp_ret_2;
    s32 temp_cr0_eq;
    u8 * temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u8 * temp_r3_4;
    u8 * temp_r3_6;
    u8 * temp_r3_7;
    u8 *temp_r3_8;
    s32 temp_r5;
    u8 * temp_r6;
    s32 temp_ret;
    s32 temp_ret_3;
    s32 temp_ret_4;
    u16 temp_r3_5;
    u8 *temp_r31;
    f32 __m2c_bw1;
    f32 __m2c_bw2;

    temp_r31 = arg0->f_010;
    if ((u32) (M2C_FIELD(temp_r31, s32 *, 0) + 0x10000) == -1U) {
        return 0;
    }
    if ((s16) M2C_FIELD(temp_r31, s16 *, 0xDE) <= 0) {
        return 0;
    }
    if (arg1 == NULL) {
        __m2c_bw1 = (arg2->f_000);
        if ((*( s32 *)(void *)&__m2c_bw1) == 1) {
            arg0->f_008 = 1;
            arg0->f_00C = 1;
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)1U) {
        temp_r0 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0)) == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 1, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
            }
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0)) == 2) {
            M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 2);
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0)) == 3) {
            temp_f3 = M2C_FIELD(temp_r31, f32 *, 0x128);
            if (temp_f3 < lbl_11_rodata_F60) {
                M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) ((*lbl_80385B00 * lbl_11_rodata_F64) + temp_f3);
                if (M2C_FIELD(temp_r31, f32 *, 0x128) == lbl_11_rodata_F60) {
                    M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) lbl_11_rodata_F60;
                }
            }
            if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x800) {
                arg0->f_008 = 2;
                arg0->f_00C = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)2U) {
        temp_r0_2 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_2)) == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0x16, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
            }
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_2)) == 3) {
            temp_f3_2 = M2C_FIELD(temp_r31, f32 *, 0x128);
            if (temp_f3_2 < lbl_11_rodata_F60) {
                M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) ((*lbl_80385B00 * lbl_11_rodata_F64) + temp_f3_2);
                if (M2C_FIELD(temp_r31, f32 *, 0x128) > lbl_11_rodata_F60) {
                    M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) lbl_11_rodata_F60;
                }
            }
            if ((s32) M2C_FIELD(temp_r31, u8 *, 0x17C) == 1) {
                M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) lbl_11_rodata_F60;
                arg0->f_008 = 4;
                arg0->f_00C = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)3U) {
        temp_r0_3 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_3)) == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 1, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
            }
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) ((*lbl_11_rodata_F6C * ((f32) fn_80015AB8(3) / *lbl_11_rodata_F70)) + lbl_11_rodata_F68);
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_F74;
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_3)) == 3) {
            temp_f2 = M2C_FIELD(temp_r31, f32 *, 0x134);
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (temp_f2 - *lbl_80385B08);
            temp_f1 = M2C_FIELD(temp_r31, f32 *, 0x134);
            if (temp_f1 == lbl_11_rodata_F74) {
                arg0->f_008 = 4;
                arg0->f_00C = 1;
            }
            temp_f2_2 = M2C_FIELD(temp_r31, f32 *, 0x14C);
            if (temp_f2_2 < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4)) {
                if (temp_f2_2 == lbl_11_rodata_F74) {
                    arg0->f_008 = 8;
                    arg0->f_00C = 1;
                }
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)4U) {
        __m2c_bw2 = (arg2->f_000);
        if ((*( s32 *)(void *)&__m2c_bw2) == 3) {
            M2C_FIELD(temp_r31, s32 *, 0x130) = fn_80015AB8(3);
            arg0->f_008 = 5;
            arg0->f_00C = 1;
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)5U) {
        temp_r0_4 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_4)) == 1) {
            if ((s32) (u16) (M2C_FIELD(temp_r31, s32 *, 0x130) - M2C_FIELD(temp_r31, s32 *, 0x94)) < 0x8000) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0xB, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
            } else {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0xC, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
            }
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_F74;
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_4)) == 3) {
            temp_ret = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (*lbl_80385AFC << 8) / 256);
            var_f1 = (*( f32 *)(void *)&(temp_ret));
            M2C_FIELD(temp_r31, s32 *, 0x94) = temp_ret;
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0x94) == (s32) M2C_FIELD(temp_r31, s32 *, 0x130)) {
                var_f1 = (f32) fn_80015AB8(3) / *lbl_11_rodata_F70;
                if (var_f1 < lbl_11_rodata_F78) {
                    arg0->f_008 = 3;
                    arg0->f_00C = 1;
                } else {
                    arg0->f_008 = 6;
                    arg0->f_00C = 1;
                }
            }
            temp_f2_3 = M2C_FIELD(temp_r31, f32 *, 0x14C);
            if (temp_f2_3 < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4)) {
                if (temp_f2_3 == lbl_11_rodata_F74) {
                    arg0->f_008 = 8;
                    arg0->f_00C = 1;
                }
            }
            if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x200) {
                arg0->f_008 = 8;
                arg0->f_00C = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)6U) {
        temp_r0_5 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_5)) == 1) {
            fn_80094B80((s32) (temp_r31 + 0x15C), 2, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) ((lbl_11_rodata_F68 * ((f32) fn_80015AB8(3) / *lbl_11_rodata_F70)) + lbl_11_rodata_F60);
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_5)) == 3) {
            M2C_FIELD(sp_frame, f32 *, 0xD4) = lbl_11_rodata_F74;
            M2C_FIELD(sp_frame, f32 *, 0xD0) = lbl_11_rodata_F74;
            M2C_FIELD(sp_frame, f32 *, 0xD8) = lbl_11_rodata_F60 / *lbl_80385AF8;
            fn_8015D214((s32) (temp_r31 + 0x40), (s32) &lbl_11_rodata_F60, (s32) &lbl_11_rodata_F74);
            fn_8015EAE8(&M2C_FIELD(sp_frame, f32 *, 0xD0), &M2C_FIELD(sp_frame, f32 *, 0xD0));
            M2C_FIELD(temp_r31, f32 *, 0x140) = M2C_FIELD(sp_frame, f32 *, 0xD0);
            M2C_FIELD(temp_r31, f32 *, 0x148) = M2C_FIELD(sp_frame, f32 *, 0xD8);
            var_f2 = M2C_FIELD(temp_r31, f32 *, 0x134);
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (var_f2 - *lbl_80385B08);
            var_f1_2 = M2C_FIELD(temp_r31, f32 *, 0x134);
            if (var_f1_2 == lbl_11_rodata_F74) {
                var_f2 = (f32) fn_80015AB8(3);
                var_f1_2 = var_f2 / *lbl_11_rodata_F70;
                if (var_f1_2 < lbl_11_rodata_F78) {
                    arg0->f_008 = 3;
                    arg0->f_00C = 1;
                } else {
                    arg0->f_008 = 4;
                    arg0->f_00C = 1;
                }
            }
            temp_f2_4 = M2C_FIELD(temp_r31, f32 *, 0x14C);
            if (temp_f2_4 < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4)) {
                if (temp_f2_4 == lbl_11_rodata_F74) {
                    arg0->f_008 = 8;
                    arg0->f_00C = 1;
                }
            }
            if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x200) {
                arg0->f_008 = 8;
                arg0->f_00C = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)7U) {
        temp_r0_6 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_6)) == 1) {
            M2C_FIELD(temp_r31, f32 *, 0x13C) = (f32) lbl_11_rodata_F68;
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F74;
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0x11, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
            }
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_6)) == 3) {
            temp_r3 = fn_8001DBB8(0);
            if (temp_r3 == 0) {
                arg0->f_008 = 1;
                arg0->f_00C = 1;
            } else {
                fn_8015E8A8(&M2C_FIELD(sp_frame, f32 *, 0xC0), temp_r3 + 0x80, temp_r31 + 0x80);
                if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                    if (M2C_FIELD(temp_r31, f32 *, 0x13C) == lbl_11_rodata_F60) {
                        temp_r3_2 = fn_80015AB8(3);
                        M2C_FIELD(temp_r31, s32 *, 0x130) = (s32) (u16) (((temp_r3_2 & 0x7FFF) + fn_8015F1BC(temp_r3_2, M2C_FIELD(sp_frame, f32 *, 0xC0), M2C_FIELD(sp_frame, f32 *, 0xC8))) - 0x4000);
                    } else {
                        temp_r3_3 = fn_80015AB8(3);
                        M2C_FIELD(temp_r31, s32 *, 0x130) = (s32) (u16) ((temp_r3_3 & 0x7FFF) + fn_8015F1BC(temp_r3_3, M2C_FIELD(sp_frame, f32 *, 0xC0), M2C_FIELD(sp_frame, f32 *, 0xC8)) + 0x4000);
                    }
                    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F60;
                    M2C_FIELD(temp_r31, f32 *, 0x13C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x13C) - lbl_11_rodata_F60);
                    if (M2C_FIELD(temp_r31, f32 *, 0x13C) == lbl_11_rodata_F74) {
                        arg0->f_008 = 8;
                        arg0->f_00C = 1;
                    }
                }
                M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (*lbl_80385AFC << 8) / 256);
                M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (*lbl_80385B08 * (lbl_11_rodata_F7C * fn_8015F068((u32) M2C_FIELD(temp_r31, s32 *, 0x94))));
                M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) (*lbl_80385B08 * (lbl_11_rodata_F7C * fn_8015EFD0(M2C_FIELD(temp_r31, s32 *, 0x94))));
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - *lbl_80385B08);
                if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x200) {
                    arg0->f_008 = 0xB;
                    arg0->f_00C = 1;
                }
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)8U) {
        temp_r0_7 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_7)) == 1) {
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 0x11, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
            }
            M2C_FIELD(temp_r31, f32 *, 0x138) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F74;
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_7)) == 3) {
            temp_r3_4 = fn_8001DBB8(0);
            if (temp_r3_4 == 0) {
                arg0->f_008 = 1;
                arg0->f_00C = 1;
            } else {
                fn_8015E8A8(&M2C_FIELD(sp_frame, f32 *, 0xB0), temp_r3_4 + 0x80, temp_r31 + 0x80);
                if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                    M2C_FIELD(temp_r31, s32 *, 0x130) = fn_8015F1BC((s32) &lbl_11_rodata_F74, M2C_FIELD(sp_frame, f32 *, 0xB0), M2C_FIELD(sp_frame, f32 *, 0xB8));
                    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F60;
                    temp_f1_2 = M2C_FIELD(temp_r31, f32 *, 0x14C);
                    if ((temp_f1_2 == lbl_11_rodata_F74) && (M2C_FIELD(temp_r31, f32 *, 0x14C) < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 3)) && (fn_11_41F98((s32) (temp_r31 + 0x80)) == 1)) {
                        arg0->f_008 = 0xB;
                        arg0->f_00C = 1;
                    }
                }
                M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (*lbl_80385AFC << 8) / 256);
                M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (*lbl_80385B08 * (lbl_11_rodata_F7C * fn_8015F068((u32) M2C_FIELD(temp_r31, s32 *, 0x94))));
                M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) (*lbl_80385B08 * (lbl_11_rodata_F7C * fn_8015EFD0(M2C_FIELD(temp_r31, s32 *, 0x94))));
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - *lbl_80385B08);
                if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x200) {
                    arg0->f_008 = 0xB;
                    arg0->f_00C = 1;
                }
                temp_r3_5 = M2C_FIELD(temp_r31, u16 *, 0x122);
                if (temp_r3_5 & 0x400) {
                    arg0->f_008 = 7;
                    arg0->f_00C = 1;
                } else if (temp_r3_5 & 0x80) {
                    M2C_FIELD(temp_r31, f32 *, 0x138) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x138) + *lbl_80385B08);
                    if (M2C_FIELD(temp_r31, f32 *, 0x138) == lbl_11_rodata_F80) {
                        arg0->f_008 = 7;
                        arg0->f_00C = 1;
                    }
                } else {
                    M2C_FIELD(temp_r31, f32 *, 0x138) = (f32) lbl_11_rodata_F74;
                }
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)9U) {
        temp_r0_8 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_8)) == 1) {
            M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) | 1);
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_8)) == 3) {
            temp_r3_6 = fn_8001DBB8(0);
            if (temp_r3_6 == 0) {
                arg0->f_008 = 1;
                arg0->f_00C = 1;
            } else if (!(M2C_FIELD(temp_r31, u16 *, 0x122) & 1)) {
                fn_8015E8A8(&M2C_FIELD(sp_frame, f32 *, 0x90), temp_r3_6 + 0x80, temp_r31 + 0x80);
                temp_ret_2 = fn_8015ECE4((s32) &M2C_FIELD(sp_frame, f32 *, 0x90));
                temp_ret_3 = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), fn_8015F1BC((*( s32 *)(void *)&(temp_ret_2)), M2C_FIELD(sp_frame, f32 *, 0x90), M2C_FIELD(sp_frame, f32 *, 0x98)), (s32) (*lbl_80385AFC << 8) / 256);
                M2C_FIELD(temp_r31, s32 *, 0x94) = temp_ret_3;
                M2C_FIELD(sp_frame, f32 *, 0xA4) = lbl_11_rodata_F74;
                M2C_FIELD(sp_frame, f32 *, 0xA0) = lbl_11_rodata_F74;
                M2C_FIELD(sp_frame, f32 *, 0xA8) = (fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5) / *lbl_80385AF8) * lbl_11_rodata_F84;
                fn_8015D1C4((s32) &lbl_11_rodata_F84, (s32) lbl_80385AF8);
                fn_8015D840(M2C_FIELD(temp_r31, f32 *, 0x80), M2C_FIELD(temp_r31, f32 *, 0x84), M2C_FIELD(temp_r31, f32 *, 0x88));
                fn_8015D484(M2C_FIELD(temp_r31, s32 *, 0x130) + M2C_FIELD(temp_r31, s32 *, 0x94));
                fn_8015D2A4(M2C_FIELD(temp_r31, s32 *, 0x90));
                fn_8015D660(M2C_FIELD(temp_r31, s32 *, 0x98));
                fn_8015D25C(&M2C_FIELD(sp_frame, f32 *, 0x120));
                fn_8015EAE8(&M2C_FIELD(sp_frame, f32 *, 0xA0), &M2C_FIELD(sp_frame, f32 *, 0xA0));
                M2C_FIELD(temp_r31, f32 *, 0x140) = M2C_FIELD(sp_frame, f32 *, 0xA0);
                M2C_FIELD(temp_r31, f32 *, 0x148) = M2C_FIELD(sp_frame, f32 *, 0xA8);
                temp_f2_5 = M2C_FIELD(temp_r31, f32 *, 0x134);
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (temp_f2_5 - *lbl_80385B08);
                temp_f1_3 = M2C_FIELD(temp_r31, f32 *, 0x134);
                if (temp_f1_3 == lbl_11_rodata_F74) {
                    M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) | 1);
                    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F74;
                    temp_f1_4 = fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 4);
                    if (temp_ret_2 > temp_f1_4) {
                        arg0->f_008 = 3;
                        arg0->f_00C = 1;
                    } else {
                        temp_f2_6 = M2C_FIELD(temp_r31, f32 *, 0x14C);
                        if ((temp_f2_6 > fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 3)) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((temp_f2_6 == lbl_11_rodata_F74) != 0))) {
                            arg0->f_008 = 8;
                            arg0->f_00C = 1;
                        } else {
                            fn_80015AB8(3);
                            if ((((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU) == 0) && (fn_11_41F98((s32) (temp_r31 + 0x80)) == 1)) {
                                arg0->f_008 = 0xB;
                                arg0->f_00C = 1;
                            }
                        }
                    }
                }
            } else {
                fn_8015E8A8(&M2C_FIELD(sp_frame, f32 *, 0x80), temp_r3_6 + 0x80, temp_r31 + 0x80);
                temp_f31 = fn_8015ECE4((s32) &M2C_FIELD(sp_frame, f32 *, 0x80));
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (lbl_11_rodata_F78 + ((f32) fn_80015AB8(3) / *lbl_11_rodata_F70));
                M2C_FIELD(temp_r31, s32 *, 0x130) = 0xC000;
                if ((((f32) fn_80015AB8(3) / *lbl_11_rodata_F70) < lbl_11_rodata_F84) && ((f32) temp_f31 < lbl_11_rodata_F7C)) {
                    arg0->f_008 = 0xA;
                    arg0->f_00C = 1;
                } else if (fn_80015AB8(3) & 1) {
                    fn_80094B80((s32) (temp_r31 + 0x15C), 5, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
                } else {
                    M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) -M2C_FIELD(temp_r31, f32 *, 0x140);
                    M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) -M2C_FIELD(temp_r31, f32 *, 0x148);
                    temp_r5 = M2C_FIELD(temp_r31, s32 *, 0x130);
                    M2C_FIELD(temp_r31, s32 *, 0x130) = (s32) (u16) (temp_r5 + 0x8000);
                    fn_80094B80((s32) (temp_r31 + 0x15C), 4, temp_r5 + 0x10000, lbl_11_rodata_F5C);
                }
                M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) & 0xFFFE);
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)0xAU) {
        temp_r0_9 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_9)) == 1) {
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (lbl_11_rodata_F78 + ((f32) fn_80015AB8(3) / *lbl_11_rodata_F70));
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                fn_80094B80((s32) (temp_r31 + 0x15C), 3, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
            }
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_9)) == 3) {
            temp_r3_7 = fn_8001DBB8(0);
            if (temp_r3_7 == 0) {
                arg0->f_008 = 3;
                arg0->f_00C = 1;
            } else {
                fn_8015E8A8(&M2C_FIELD(sp_frame, f32 *, 0x70), temp_r3_7 + 0x80, temp_r31 + 0x80);
                var_r3 = &lbl_11_rodata_F74;
                M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - *lbl_80385B08);
                if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                    var_r3 = (const f32 *)9;
                    arg0->f_008 = 9;
                    arg0->f_00C = 1;
                }
                M2C_FIELD(temp_r31, s32 *, 0x130) = fn_8015F1BC((s32) var_r3, M2C_FIELD(sp_frame, f32 *, 0x70), M2C_FIELD(sp_frame, f32 *, 0x78));
                temp_ret_4 = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (*lbl_80385AFC << 8) / 256);
                M2C_FIELD(temp_r31, s32 *, 0x94) = temp_ret_4;
                M2C_FIELD(sp_frame, f32 *, 0x64) = lbl_11_rodata_F74;
                M2C_FIELD(sp_frame, f32 *, 0x60) = lbl_11_rodata_F74;
                M2C_FIELD(sp_frame, f32 *, 0x68) = (fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5) / *lbl_80385AF8) * lbl_11_rodata_F84;
                fn_8015D1C4((s32) &lbl_11_rodata_F84, (s32) lbl_80385AF8);
                fn_8015D840(M2C_FIELD(temp_r31, f32 *, 0x80), M2C_FIELD(temp_r31, f32 *, 0x84), M2C_FIELD(temp_r31, f32 *, 0x88));
                fn_8015D484(M2C_FIELD(temp_r31, s32 *, 0x94) + 0x8000);
                fn_8015D2A4(M2C_FIELD(temp_r31, s32 *, 0x90));
                fn_8015D660(M2C_FIELD(temp_r31, s32 *, 0x98));
                fn_8015D25C(&M2C_FIELD(sp_frame, f32 *, 0xE0));
                fn_8015EAE8(&M2C_FIELD(sp_frame, f32 *, 0x60), &M2C_FIELD(sp_frame, f32 *, 0x60));
                M2C_FIELD(temp_r31, f32 *, 0x140) = M2C_FIELD(sp_frame, f32 *, 0x60);
                M2C_FIELD(temp_r31, f32 *, 0x148) = M2C_FIELD(sp_frame, f32 *, 0x68);
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)0xBU) {
        temp_r0_10 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_10)) == 1) {
            temp_r6 = fn_8001DB04(0);
            temp_cr0_eq = temp_r6 == 0;
            M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_F74;
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_F84;
            if (temp_cr0_eq != 0) {
                arg0->f_008 = 3;
                arg0->f_00C = 1;
            } else {
                fn_8015E8A8(&M2C_FIELD(sp_frame, f32 *, 0x50), temp_r6 + 0x80, temp_r31 + 0x80);
                M2C_FIELD(temp_r31, s32 *, 0x130) = (s32) fn_8015F1BC(M2C_ERROR(/* Read from unset register $r3 */), M2C_FIELD(sp_frame, f32 *, 0x50), M2C_FIELD(sp_frame, f32 *, 0x58));
                if (((f32) fn_80015AB8(3) / *lbl_11_rodata_F70) < lbl_11_rodata_F88) {
                    M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) | 0x1000);
                    if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                        fn_80094B80((s32) (temp_r31 + 0x15C), 0xF, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
                    }
                } else if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                    fn_80094B80((s32) (temp_r31 + 0x15C), 0xD, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
                }
            }
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_10)) == 3) {
            M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x130), (s32) (((*lbl_11_rodata_F8C * fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 9)) / lbl_11_rodata_F90) / *lbl_80385AF8));
            M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - *lbl_80385B08);
            if (M2C_FIELD(temp_r31, f32 *, 0x134) == lbl_11_rodata_F74) {
                arg0->f_008 = 0xC;
                arg0->f_00C = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)0xCU) {
        temp_r0_11 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_11)) == 1) {
            temp_r3_8 = fn_8001DB04(0);
            if (temp_r3_8 == 0) {
                arg0->f_008 = 1;
                arg0->f_00C = 1;
            } else {
                M2C_FIELD(sp_frame, f32 *, 0x40) = fn_8015F068((u32) M2C_FIELD(temp_r31, s32 *, 0x94));
                M2C_FIELD(sp_frame, f32 *, 0x48) = fn_8015EFD0(M2C_FIELD(temp_r31, s32 *, 0x94));
                M2C_FIELD(sp_frame, f32 *, 0x20) = M2C_FIELD(temp_r3_8, f32 *, 0x80);
                temp_f1_5 = M2C_FIELD(temp_r3_8, f32 *, 0x84);
                M2C_FIELD(sp_frame, f32 *, 0x24) = temp_f1_5;
                M2C_FIELD(sp_frame, f32 *, 0x28) = M2C_FIELD(temp_r3_8, f32 *, 0x88);
                M2C_FIELD(sp_frame, f32 *, 0x24) = temp_f1_5 - *lbl_11_rodata_F94;
                fn_8015E8A8(&M2C_FIELD(sp_frame, f32 *, 0x30), &M2C_FIELD(sp_frame, f32 *, 0x20), temp_r31 + 0x80);
                temp_f1_6 = fn_8015ECE4((s32) &M2C_FIELD(sp_frame, f32 *, 0x30));
                if (lbl_11_rodata_F74 != temp_f1_6) {
                    M2C_FIELD(sp_frame, f32 *, 0x44) = M2C_FIELD(sp_frame, f32 *, 0x34) / temp_f1_6;
                } else {
                    M2C_FIELD(sp_frame, f32 *, 0x44) = lbl_11_rodata_F74;
                }
                M2C_FIELD(sp_frame, f32 *, 0x20) = M2C_FIELD(temp_r31, f32 *, 0x80);
                M2C_FIELD(sp_frame, f32 *, 0x24) = M2C_FIELD(temp_r31, f32 *, 0x84);
                M2C_FIELD(sp_frame, f32 *, 0x28) = M2C_FIELD(temp_r31, f32 *, 0x88);
                if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x1000) {
                    var_f31 = lbl_11_rodata_F98;
                    if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                        fn_80094B80((s32) (temp_r31 + 0x15C), 0x13, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
                    }
                } else {
                    var_f31 = lbl_11_rodata_F9C;
                    if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                        fn_80094B80((s32) (temp_r31 + 0x15C), 0x12, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
                    }
                }
                M2C_FIELD(sp_frame, f32 *, 0x24) += var_f31;
                fn_11_42154((s32) temp_r31, (s32) &M2C_FIELD(sp_frame, f32 *, 0x20), (s32) &M2C_FIELD(sp_frame, f32 *, 0x40), 0x5E);
                M2C_FIELD(sp_frame, f32 *, 0x14) = M2C_FIELD(lbl_11_rodata_F50, f32 *, 4);
                M2C_FIELD(sp_frame, f32 *, 0x10) = M2C_FIELD(lbl_11_rodata_F50, f32 *, 0);
                M2C_FIELD(sp_frame, f32 *, 0x18) = M2C_FIELD(lbl_11_rodata_F50, f32 *, 8);
                M2C_FIELD(sp_frame, f32 *, 0x14) = var_f31;
                fn_800CF3D0((s32) temp_r31, 0x5E, (s32) (temp_r31 + 0x40), (s32) &M2C_FIELD(sp_frame, f32 *, 0x10), 1, (s32) &lbl_11_rodata_F9C, (s32) lbl_11_rodata_F50, lbl_11_rodata_F9C);
            }
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_11)) == 3) {
            if ((s32) M2C_FIELD(temp_r31, u8 *, 0x17C) == 1) {
                arg0->f_008 = 0xD;
                arg0->f_00C = 1;
            }
            return 1;
        }
        goto block_198;
    }
    if (arg1 == (S_fn_11_1B6D0_1 *)0xDU) {
        temp_r0_12 = arg2->f_000;
        if ((*( s32 *)(void *)&(temp_r0_12)) == 2) {
            if (M2C_FIELD(temp_r31, u16 *, 0x122) & 0x1000) {
                if ((u32) M2C_FIELD(temp_r31, u32 *, 0x158) != 0U) {
                    fn_80094B80((s32) (temp_r31 + 0x15C), 0x14, (s32) &lbl_11_rodata_F5C, lbl_11_rodata_F5C);
                }
            } else {
                arg0->f_008 = 9;
                arg0->f_00C = 1;
            }
            M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) & 0xFFFFEFFF);
            return 1;
        }
        if ((*( s32 *)(void *)&(temp_r0_12)) == 3) {
            if ((s32) M2C_FIELD(temp_r31, u8 *, 0x17C) == 1) {
                arg0->f_008 = 9;
                arg0->f_00C = 1;
            }
            return 1;
        }
block_198:
        return 0;
    }
    return 0;
}
