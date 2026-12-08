#include "types.h"
extern u32 lbl_80385418;
extern u32 fn_17_7D9C();

typedef struct S_fn_17_6B84_0 {
    u8 * f_000;
    u8 pad_004[0x8];
    f32 f_00C;
    u8 pad_010[0x4];
    f32 f_014;
    u8 pad_018[0x8];
    s32 f_020;
    u8 pad_024[0x10];
    s32 f_034;
    u8 pad_038[0xC8];
    u8 *f_100;
    u8 pad_104[0x4];
    s32 f_108;
    s32 f_10C;
    u8 pad_110[0x24];
    u8 f_134;
    u8 pad_135[0x33];
    u8 f_168;
    u8 pad_169[0xF];
    u8 f_178;
    u8 pad_179[0x5];
    u8 f_17E;
    u8 pad_17F[0x5];
    u8 f_184;
    u8 pad_185[0x5];
    u8 f_18A;
    u8 pad_18B[0x5];
    u8 f_190;
    u8 pad_191[0x5];
    u8 f_196;
    u8 pad_197[0xD];
    s32 f_1A4;
    u8 pad_1A8[0x14];
    s32 f_1BC;
    u8 pad_1C0[0xF8];
    s32 f_2B8;
    f32 f_2BC;
    s32 f_2C0;
    f32 f_2C4;
    f32 f_2C8;
    s32 f_2CC;
    u8 f_2D0;
    u8 f_2D1;
    u8 f_2D2;
} S_fn_17_6B84_0;
typedef struct S_fn_17_6B84_1 {
    f32 f_000;
    u8 pad_004[0x17A];
    u8 f_17E;
    u8 pad_17F[0x25];
    s32 f_1A4;
} S_fn_17_6B84_1;
typedef struct S_fn_17_6B84_2 {
    f32 f_000;
    u8 pad_004[0x164];
    u8 f_168;
    u8 pad_169[0x2D];
    u8 f_196;
} S_fn_17_6B84_2;
typedef struct S_fn_17_6B84_3 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_fn_17_6B84_3;
extern s32 fn_80091E9C(u32, u32, u32, u32, f32, f32);
extern void fn_800940CC(void *a, void *b, void *c);
extern s32 fn_80094654(f32);
typedef struct S100 {
    u8 pad_000[0xC8];
    s32 f_0C8;
    u8 pad_0CC[0x9C];
    u8 byte[0x38];
    f32 f_1A0;
    s32 word[0x40];
} S100;

typedef struct V2 { s32 x, y; } V2;
typedef struct V3 { s32 x, y, z; } V3;

extern f32 fn_8003C92C(f32, f32);
extern void fn_80091020(s32, f32);
extern void fn_80094B80(void *dst, u32 mode, f32 f);
extern void fn_80094D18(void *dst, u32 mode);
extern void fn_800D23DC(void *out, const f32 *v, f32 f);
extern void fn_800D2718(void *out, const f32 *v, f32 f);
extern void fn_800D2EF8(void *out, void *dst);
extern void fn_800D32DC(void *out, u32 mode, f32 a, f32 b);
extern const f32 lbl_17_rodata_12C;
extern const f32 lbl_17_rodata_13C;
extern const f32 lbl_17_rodata_150;
extern const f32 lbl_17_rodata_154;
extern const f32 lbl_17_rodata_1B8;
extern const f32 lbl_17_rodata_1C0;
extern const f32 lbl_17_rodata_1C4;
extern const f32 lbl_17_rodata_1C8;
extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_C8;
extern const f32 lbl_17_rodata_F8;
extern u8 jumptable_17_data_348[];
extern f32 *lbl_17_bss_268;
extern const f32 lbl_17_rodata_1BC;
extern u8 lbl_17_rodata_A0[];
extern const f32 lbl_17_rodata_CC;
extern const f32 lbl_17_rodata_D8;
extern const f32 lbl_80385B08;

s32 fn_17_6B84(S_fn_17_6B84_0 *arg0, S_fn_17_6B84_1 *arg1, S_fn_17_6B84_2 *arg2, S_fn_17_6B84_3 *arg3, f32 farg0, f32 farg1) {
    V3 g1t;
    V3 g2t;
    V3 g3t;
    V2 g1c3;
    V2 g1c2;
    V2 g1c1;
    V2 g1c0;
    V2 g1o;
    V2 g1b;
    V2 g2c3;
    V2 g2c2;
    V2 g2c1;
    V2 g2c0;
    V2 g2o;
    V2 g2b;
    V2 g3c3;
    V2 g3c2;
    V2 g3c1;
    V2 g3c0;
    V2 g3o;
    V2 g3b;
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
    u8 *temp_r31;
    S100 *pS;
    s32 temp_r3_2;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r5_2;
    s32 var_r3;
    s32 var_r5;
    s32 var_r5_2;
    u8 temp_r3;
    u8 temp_r3_5;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    void *temp_r4;
    void *temp_r5;

    temp_r31 = arg0->f_100;
    pS = (S100 *)temp_r31;
    temp_r3_2 = arg0->f_10C;
    temp_r5 = (void *)(temp_r31 + temp_r3_2);
    if ((u8) M2C_FIELD(temp_r5, u8 *, 0x168) == 4) {
        temp_r0 = arg0->f_034;
        switch (temp_r0) {                          /* switch 1; irregular */
        case 1:                                     /* switch 1 */
            if ((s32) arg0->f_108 == 2) {
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
            }
            break;
        case 2:                                     /* switch 1 */
            if ((s32) arg0->f_108 >= 0xC) {
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x172) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x172) - 1);
            }
            break;
        case 3:                                     /* switch 1 */
            M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
            M2C_FIELD(temp_r31, u8 *, 0x174) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x174) - 1);
            break;
        }
        pS->byte[0x2E + (arg0->f_10C)] = 0;
        pS->word[6 + (arg0->f_10C)] = 0;
        temp_r3 = M2C_FIELD(temp_r31, u8 *, 0x177) + 1;
        M2C_FIELD(temp_r31, u8 *, 0x177) = temp_r3;
        M2C_FIELD(temp_r31, s8 *, 0x23C) = 1;
        arg0->f_034 = 0;
        arg0->f_2D2 = 1;
        arg0->f_020 = (s32) &fn_17_7D9C;
        return (s32) temp_r3;
    }
    temp_r0_2 = arg0->f_034;
    switch (temp_r0_2) {                            /* switch 2; irregular */
    case 0:                                         /* switch 2 */
        temp_r0_3 = arg0->f_108;
        switch (temp_r0_3) {                        /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            M2C_FIELD(temp_r5, s8 *, 0x196) = 0;
            var_r5 = 1;
            if ((arg0->f_10C % 3) == 0) {
                var_r5 = 2;
            }
            arg0->f_2B8 = var_r5;
            fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
            arg0->f_2BC = lbl_17_rodata_C8 + fn_8003C92C(lbl_17_rodata_1B8, lbl_17_rodata_154);
            arg0->f_108 += 1;
            /* fallthrough */
        case 1:                                     /* switch 3 */
            temp_r3_3 = temp_r31 + arg0->f_10C;
            if (temp_r3_3[0x178] != 0) {
                temp_r3_3[0x178] = 0U;
                arg0->f_034 = (s32) pS->byte[0x0 + (arg0->f_10C)];
                arg0->f_108 = 0;
            }
            break;
        }
        break;
    case 1:                                         /* switch 2 */
        temp_r0_4 = arg0->f_108;
        switch (temp_r0_4) {                        /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            M2C_FIELD(temp_r5, s8 *, 0x196) = 0;
            arg0->f_2B8 = 6;
            fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
            arg0->f_2BC = lbl_17_rodata_D8;
            arg0->f_2C4 = lbl_17_rodata_1BC;
            g1t = *(V3 *)lbl_17_rodata_A0;
            g1b.x = 0;
            switch (g1b.x) {
            case 0:
                g1b.y = -1;
                break;
            }
            fn_800D335C((u32) &g1o, (u32) &g1b, (u32) arg0, 0xE4U, (u32) &g1t, 0U, 0U, 1U, lbl_17_rodata_13C);
            g1c0 = g1b;
            fn_800D2EF8(&g1c0, &arg0->pad_038[8]);
            g1c1 = g1b;
            fn_800D2718(&g1c1, &lbl_17_rodata_C0, lbl_17_rodata_C0);
            g1c2 = g1b;
            fn_800D32DC(&g1c2, 0U, lbl_17_rodata_CC, lbl_17_rodata_12C);
            g1c3 = g1b;
            fn_800D23DC(&g1c3, &lbl_17_rodata_CC, lbl_17_rodata_CC);
            arg0->f_108 += 1;
            break;
        case 1:                                     /* switch 4 */
            arg0->f_2C4 -= lbl_80385B08;
            if (arg0->f_2C4 <= lbl_17_rodata_C0) {
                pS->byte[0x2E + (arg0->f_10C)] = 1;
                M2C_FIELD(temp_r31, u8 *, 0x171) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x171) - 1);
                arg0->f_108 += 1;
            }
            break;
        case 2:                                     /* switch 4 */
            if ((s8) arg0->f_134 != 0) {
                arg0->f_2B8 = 7;
                fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                arg0->f_2C4 = lbl_17_rodata_1C0;
                arg0->f_108 += 1;
            }
            break;
        case 3:                                     /* switch 4 */
            arg0->f_2C4 -= lbl_80385B08;
            if (arg0->f_2C4 <= lbl_17_rodata_C0) {
                arg0->f_2B8 = 8;
                fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                arg0->f_108 += 1;
            }
            break;
        case 4:                                     /* switch 4 */
            if ((s8) arg0->f_134 != 0) {
                M2C_FIELD(temp_r5, s8 *, 0x196) = 0;
                pS->byte[0x0 + (arg0->f_10C)] = 0;
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                arg0->f_034 = 0;
                arg0->f_108 = 0;
            }
            break;
        }
        break;
    case 2:                                         /* switch 2 */
        pS->word[0 + temp_r3_2] = (s32) (pS->word[0 + temp_r3_2] + 1);
        temp_r0_5 = arg0->f_108;
        switch (temp_r0_5) {                        /* switch 5 */
        case 0:                                     /* switch 5 */
            M2C_FIELD(temp_r31, s8 *, 0x19C) = 1;
            if (M2C_FIELD(temp_r31, f32 *, 0x1A0) > lbl_17_rodata_C8) {
                arg0->f_108 = 1;
            }
            break;
        case 1:                                     /* switch 5 */
            if (M2C_FIELD(temp_r31, f32 *, 0x1A0) < lbl_17_rodata_C8) {
                pS->byte[0x16 + (arg0->f_10C)] = 1;
                arg0->f_108 = 2;
            }
            break;
        case 2:                                     /* switch 5 */
            pS->byte[0x16 + (arg0->f_10C)] = 2;
            arg0->f_2C8 = lbl_17_rodata_C8;
            if ((u8) arg0->f_100[0x184 + arg0->f_10C] == 0) {
                arg0->f_2B8 = 9;
            } else {
                arg0->f_2B8 = 0x12;
            }
            fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
            arg0->f_2BC = lbl_17_rodata_C8;
            arg0->f_108 = 3;
            /* fallthrough */
        case 3:                                     /* switch 5 */
            arg0->f_2C8 -= lbl_80385B08;
            if (arg0->f_2C8 <= lbl_17_rodata_C0) {
                pS->byte[0x16 + (arg0->f_10C)] = 3;
                M2C_FIELD(temp_r31, s8 *, 0x23A) = 1;
                arg0->f_108 = 4;
            }
            break;
        case 4:                                     /* switch 5 */
            if ((s8) arg0->f_134 != 0) {
                if ((u8) arg0->f_100[0x184 + arg0->f_10C] == 0) {
                    arg0->f_2B8 = 0xA;
                } else {
                    arg0->f_2B8 = 0x13;
                }
                fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                arg0->f_2BC = lbl_17_rodata_C8;
                pS->byte[0x16 + (arg0->f_10C)] = 4;
                arg0->f_108 = 5;
            }
            break;
        case 5:                                     /* switch 5 */
            temp_r4_2 = arg0->f_10C;
            if ((u8) pS->byte[0x28 + arg0->f_10C] != 0) {
                arg0->f_108 = 0xC;
            } else if ((s32) M2C_FIELD(temp_r31, s32 *, 0xC8) != 2) {
                arg0->f_108 = 0xA;
            } else if ((u8) M2C_FIELD(temp_r31, u8 *, 0x20F) != 0) {
                temp_r0_6 = M2C_FIELD(temp_r31, s32 *, 0x1A4);
                var_r5_2 = 0;
                var_r3 = 0;
                if (var_r5_2 < temp_r0_6) {
                    var_r5_2 = temp_r0_6;
                    var_r3 = 0;
                }
                temp_r0_7 = M2C_FIELD(temp_r31, s32 *, 0x1A8);
                if (var_r5_2 < temp_r0_7) {
                    var_r5_2 = temp_r0_7;
                    var_r3 = 1;
                }
                temp_r0_8 = M2C_FIELD(temp_r31, s32 *, 0x1AC);
                if (var_r5_2 < temp_r0_8) {
                    var_r5_2 = temp_r0_8;
                    var_r3 = 2;
                }
                temp_r0_9 = M2C_FIELD(temp_r31, s32 *, 0x1B0);
                if (var_r5_2 < temp_r0_9) {
                    var_r5_2 = temp_r0_9;
                    var_r3 = 3;
                }
                temp_r0_10 = M2C_FIELD(temp_r31, s32 *, 0x1B4);
                if (var_r5_2 < temp_r0_10) {
                    var_r5_2 = temp_r0_10;
                    var_r3 = 4;
                }
                if (var_r5_2 < (s32) M2C_FIELD(temp_r31, s32 *, 0x1B8)) {
                    var_r3 = 5;
                }
                if (var_r3 == temp_r4_2) {
                    if ((u8) arg0->f_100[0x184 + arg0->f_10C] == 0) {
                        arg0->f_2B8 = 0xB;
                    } else {
                        arg0->f_2B8 = 0x14;
                    }
                    fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                    arg0->f_2BC = lbl_17_rodata_C8;
                    M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) + 1);
                    pS->byte[0x16 + (arg0->f_10C)] = 5;
                    arg0->f_108 = 6;
                }
            }
            break;
        case 6:                                     /* switch 5 */
            if ((u8) pS->byte[0x28 + (arg0->f_10C)] != 0) {
                M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                arg0->f_108 = 0xC;
            } else if ((s8) arg0->f_134 != 0) {
                g2b.x = 0;
                g2t = *(V3 *)lbl_17_rodata_A0;
                switch (g2b.x) {
                case 0:
                    g2b.y = -1;
                    break;
                }
                fn_800D335C((u32) &g2o, (u32) &g2b, (u32) arg0, 0xE4U, (u32) &g2t, 0U, 0U, 1U, lbl_17_rodata_13C);
                g2c0 = g2b;
                fn_800D2EF8(&g2c0, &arg0->pad_038[8]);
                g2c1 = g2b;
                fn_800D2718(&g2c1, &lbl_17_rodata_C0, lbl_17_rodata_C0);
                g2c2 = g2b;
                fn_800D32DC(&g2c2, 0U, lbl_17_rodata_CC, lbl_17_rodata_12C);
                g2c3 = g2b;
                fn_800D23DC(&g2c3, &lbl_17_rodata_CC, lbl_17_rodata_CC);
                if ((u8) arg0->f_100[0x184 + arg0->f_10C] == 0) {
                    arg0->f_2B8 = 0xC;
                } else {
                    arg0->f_2B8 = 0x15;
                }
                fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                arg0->f_2BC = lbl_17_rodata_C8;
                if ((u8) pS->byte[0x1C + (arg0->f_10C)] == 0) {
                    arg0->f_2C8 = lbl_17_bss_268[3];
                } else {
                    arg0->f_2C8 = lbl_17_bss_268[5];
                }
                arg0->f_2D0 = 1;
                arg0->f_108 = 7;
            }
            break;
        case 7:                                     /* switch 5 */
            if ((u8) pS->byte[0x28 + (arg0->f_10C)] != 0) {
                M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                arg0->f_108 = 0xC;
            } else {
                arg0->f_2C8 -= lbl_80385B08;
                if (arg0->f_2C8 <= lbl_17_rodata_C0) {
                    pS->byte[0x16 + (arg0->f_10C)] = 6;
                    pS->byte[0x22 + (arg0->f_10C)] = 0;
                    arg0->f_2CC = 0;
                    arg0->f_108 = 8;
                }
            }
            break;
        case 8:                                     /* switch 5 */
            temp_r4_3 = arg0->f_10C;
            temp_r3_4 = (void *)(temp_r31 + temp_r4_3);
            if ((u8) M2C_FIELD(temp_r3_4, u8 *, 0x190) != 0) {
                M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                arg0->f_108 = 0xC;
            } else {
                if (arg0->f_2CC < (s32) M2C_FIELD(temp_r3_4, u8 *, 0x18A)) {
                    if ((u8) arg0->f_100[0x184 + temp_r4_3] == 0) {
                        arg0->f_2B8 = 0xD;
                        fn_80094D18(&arg0->pad_110[4], arg0->f_2B8);
                        arg0->f_2BC = lbl_17_rodata_C8;
                        arg0->f_2C0 = 1;
                    } else if (temp_r5_2 == 0) {
                        arg0->f_2B8 = 0x16;
                        fn_80094D18(&arg0->pad_110[4], arg0->f_2B8);
                        arg0->f_2BC = lbl_17_rodata_C8;
                        arg0->f_2C0 = 1;
                    }
                    arg0->f_2CC = (s32) pS->byte[0x22 + (arg0->f_10C)];
                }
                if ((u8) pS->byte[0x16 + (arg0->f_10C)] == 7) {
                    arg0->f_2D0 = 0;
                    arg0->f_2C8 = lbl_17_rodata_154;
                    arg0->f_108 = 9;
                }
            }
            break;
        case 9:                                     /* switch 5 */
            if ((u8) pS->byte[0x28 + (arg0->f_10C)] != 0) {
                M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                arg0->f_108 = 0xC;
            } else {
                arg0->f_2C8 -= lbl_80385B08;
                if (arg0->f_2C8 <= lbl_17_rodata_C0) {
                    temp_r3_5 = M2C_FIELD(temp_r31, u8 *, 0x19D);
                    if (temp_r3_5 != 0) {
                        M2C_FIELD(temp_r31, u8 *, 0x19D) = (u8) (temp_r3_5 - 1);
                    } else {
                        M2C_FIELD(temp_r31, u8 *, 0x19D) = 3U;
                        M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                        M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                        pS->word[0 + (arg0->f_10C)] = 0;
                        if ((u8) arg0->f_100[0x184 + arg0->f_10C] == 0) {
                            arg0->f_2B8 = 0xA;
                        } else {
                            arg0->f_2B8 = 0x13;
                        }
                        fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                        arg0->f_2BC = lbl_17_rodata_C8;
                        pS->byte[0x16 + (arg0->f_10C)] = 4;
                        arg0->f_108 = 5;
                    }
                }
            }
            break;
        case 10:                                    /* switch 5 */
            temp_r4_4 = arg0->f_10C;
            if ((u8) pS->byte[0x28 + arg0->f_10C] != 0) {
                arg0->f_108 = 0xC;
            } else {
                temp_r0_11 = M2C_FIELD(temp_r31, s32 *, 0xC8);
                if (temp_r0_11 != 2) {
                    if (temp_r0_11 < 2) {
                        if (temp_r0_11 < 0) {

                        } else {
                            if ((u8) arg0->f_100[0x184 + temp_r4_4] == 0) {
                                arg0->f_2B8 = 0x11;
                            } else {
                                arg0->f_2B8 = 0x1A;
                            }
                            fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                            arg0->f_2BC = lbl_17_rodata_C8;
                            pS->byte[0x16 + (arg0->f_10C)] = 8;
                            arg0->f_108 = 0xB;
                        }
                    }
                } else {
                    if ((u8) arg0->f_100[0x184 + temp_r4_4] == 0) {
                        arg0->f_2B8 = 0xA;
                    } else {
                        arg0->f_2B8 = 0x13;
                    }
                    fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                    arg0->f_2BC = lbl_17_rodata_C8;
                    pS->byte[0x16 + (arg0->f_10C)] = 4;
                    arg0->f_108 = 5;
                }
            }
            break;
        case 11:                                    /* switch 5 */
            if ((s8) arg0->f_134 != 0) {
                pS->byte[0x0 + (arg0->f_10C)] = 0;
                pS->byte[0x16 + (arg0->f_10C)] = 0;
                pS->word[0 + (arg0->f_10C)] = 0;
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x172) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x172) - 1);
                arg0->f_034 = 0;
                arg0->f_108 = 0;
            }
            break;
        case 12:                                    /* switch 5 */
            arg0->f_2D0 = 0;
            if ((u8) arg0->f_100[0x184 + arg0->f_10C] == 0) {
                arg0->f_2B8 = 0xE;
            } else {
                arg0->f_2B8 = 0x17;
            }
            fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
            arg0->f_2BC = lbl_17_rodata_C8;
            arg0->f_2C8 = lbl_17_rodata_C0;
            pS->byte[0x2E + (arg0->f_10C)] = 1;
            arg0->f_108 = 0xD;
            break;
        case 13:                                    /* switch 5 */
            arg0->f_2C8 += lbl_80385B08;
            if ((s8) arg0->f_134 != 0) {
                if ((u8) arg0->f_100[0x184 + arg0->f_10C] == 0) {
                    arg0->f_2B8 = 0xF;
                } else {
                    arg0->f_2B8 = 0x18;
                }
                fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                arg0->f_2BC = lbl_17_rodata_C8;
            }
            if (arg0->f_2C8 >= lbl_17_rodata_12C) {
                if ((u8) arg0->f_100[0x184 + arg0->f_10C] == 0) {
                    arg0->f_2B8 = 0x10;
                } else {
                    arg0->f_2B8 = 0x19;
                }
                fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
                arg0->f_2BC = lbl_17_rodata_C8;
                arg0->f_108 = 0xE;
            }
            break;
        case 14:                                    /* switch 5 */
            if ((s8) arg0->f_134 != 0) {
                pS->byte[0x2E + (arg0->f_10C)] = 0;
                pS->byte[0x0 + (arg0->f_10C)] = 0;
                pS->byte[0x16 + (arg0->f_10C)] = 0;
                pS->word[0 + (arg0->f_10C)] = 0;
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x172) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x172) - 1);
                arg0->f_034 = 0;
                arg0->f_108 = 0;
            }
            break;
        }
        break;
    case 3:                                         /* switch 2 */
        temp_r0_12 = arg0->f_108;
        switch (temp_r0_12) {                       /* switch 6; irregular */
        case 0:                                     /* switch 6 */
            g3b.x = 0;
            g3t = *(V3 *)lbl_17_rodata_A0;
            switch (g3b.x) {
            case 0:
                g3b.y = -1;
                break;
            }
            fn_800D335C((u32) &g3o, (u32) &g3b, (u32) arg0, 0xE4U, (u32) &g3t, 0U, 0U, 1U, lbl_17_rodata_13C);
            g3c0 = g3b;
            fn_800D2EF8(&g3c0, &arg0->pad_038[8]);
            g3c1 = g3b;
            fn_800D2718(&g3c1, &lbl_17_rodata_C0, lbl_17_rodata_C0);
            g3c2 = g3b;
            fn_800D32DC(&g3c2, 0U, lbl_17_rodata_CC, lbl_17_rodata_12C);
            g3c3 = g3b;
            fn_800D23DC(&g3c3, &lbl_17_rodata_CC, lbl_17_rodata_CC);
            arg0->f_2B8 = 3;
            fn_80094B80(&arg0->pad_110[4], arg0->f_2B8, lbl_17_rodata_150);
            arg0->f_2BC = lbl_17_rodata_C8;
            arg0->f_2D1 = 0;
            arg0->f_108 += 1;
            break;
        case 1:                                     /* switch 6 */
            if (M2C_FIELD(temp_r31, f32 *, 0x1F0) >= lbl_17_rodata_1C4) {
                arg0->f_2D1 = 1;
                fn_80091E9C(0x2EU, 0U, 0U, 0U, lbl_17_rodata_C8, lbl_17_rodata_C0);
                arg0->f_108 += 1;
            }
            break;
        case 2:                                     /* switch 6 */
            if (M2C_FIELD(temp_r31, f32 *, 0x1F0) >= lbl_17_rodata_F8) {
                fn_80091020(fn_80091E9C(0x22U, 0U, 0U, 0U, lbl_17_rodata_C8, lbl_17_rodata_C0), lbl_17_rodata_1C8);
                arg0->f_2B8 = 5;
                fn_80094D18(&arg0->pad_110[4], arg0->f_2B8);
                arg0->f_2BC = lbl_17_rodata_C8;
                arg0->f_2C0 = 1;
                arg0->f_108 += 1;
            }
            break;
        case 3:                                     /* switch 6 */
            if ((s8) arg0->f_134 != 0) {
                M2C_FIELD(temp_r5, u8 *, 0x168) = 0U;
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x174) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x174) - 1);
                arg0->f_034 = 0;
                arg0->f_108 = 0;
            }
            break;
        }
        break;
    }
    fn_800940CC(&arg0->pad_135[3], &arg0->pad_110[4], &lbl_80385418 + 8);
    return fn_80094654(arg0->f_2BC);
}
