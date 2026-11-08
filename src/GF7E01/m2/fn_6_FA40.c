#include "types.h"

typedef struct S_E60 { s8 b[60]; } S_E60;

typedef struct S_fn_6_FA40_0 {
    s32 f_000;
    u8 f_004;
    u8 pad_005[0x1];
    u8 f_006;
    u8 pad_007[0xA];
    u8 f_011;
    u8 f_012;
    u8 f_013;
    u8 f_014;
    u8 pad_015[0xB];
    s32 f_020;
    u8 pad_024[0x2C];
    u8 f_050;
    u8 pad_051[0x2];
    u8 f_053;
    u8 pad_054[0x8];
    f32 f_05C;
    f32 f_060;
    u8 pad_064[0x8];
    f32 f_06C;
    u8 pad_070[0x18];
    s32 f_088;
    u8 pad_08C[0x4];
    s32 f_090;
    u8 pad_094[0x4];
    s32 f_098;
    u8 pad_09C[0x10];
    s32 f_0AC;
    u8 * f_0B0;
    f32 f_0B4;
    f32 f_0B8;
    u8 pad_0BC[0x50];
    s32 f_10C;
    u8 pad_110[0x14];
    f32 f_124;
    u8 pad_128[0x14];
    u8 f_13C;
    u8 f_13D;
    s8 f_13E;
    u8 pad_13F[0x1];
    u8 f_140;
    u8 pad_141[0x1C];
    s8 f_15D;
    u8 pad_15E[0x76];
    u8 * f_1D4;
    u8 pad_1D8[0x125];
    s8 f_2FD;
    u8 pad_2FE[0x1];
    u8 f_2FF;
    u8 f_300;
    u8 f_301;
    u8 f_302;
    u8 f_303;
} S_fn_6_FA40_0;
typedef struct S_fn_6_FA40_1 {
    f32 f_000;
    u8 pad_004[0xC];
    u8 * f_010;
    u8 pad_014[0x7];
    u8 f_01B;
    u8 pad_01C[0x1];
    u8 f_01D;
} S_fn_6_FA40_1;
typedef struct S_fn_6_FA40_2 {
    f32 f_000;
    u8 pad_004[0x19];
    u8 f_01D;
} S_fn_6_FA40_2;
extern f32 fn_8015EFD0(s32, f32, f32);
extern s32 fn_6_11184(s32);
extern s32 fn_6_4084(s32, s32, s32);
extern s32 fn_8001CC7C(void);
extern s32 fn_800A0DEC(s32);
extern s32 fn_8_40D0(s32, s32);
extern void * fn_6_D5D4(s32, s32);
extern void * fn_8001CAB4(s32);
extern void fn_6_D4AC(u8 *, s32);
extern void fn_6_D510(u8 *, s32);
extern void fn_8003CE84(s32, s32);
extern void fn_8003CFD0(s32, s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_800A0E08(u32);
extern void fn_800A0E4C(s32, s32);
extern void fn_800A8D94(u8, u8);
extern M2C_UNK fn_800A8DA8(s32);
extern void fn_8_4144(s32, s32, s32, s32);
extern void fn_8_4174(s32, s32, s32);
extern M2C_UNK fn_8_4DDC(s32);
__declspec(section ".data") extern const f32 lbl_6_rodata_790;
__declspec(section ".data") extern const f32 lbl_6_rodata_79C;
__declspec(section ".data") extern const f32 lbl_6_rodata_87C;
__declspec(section ".data") extern const f32 lbl_6_rodata_970;
__declspec(section ".data") extern const f32 lbl_6_rodata_974;
__declspec(section ".data") extern const f32 lbl_6_rodata_978;
extern u8 jumptable_6_data_BB4[];
__declspec(section ".data") extern f32 lbl_6_rodata_84C;
extern u8 lbl_802995E0[];
extern u8 lbl_802A2D0C[];
extern u8 lbl_802B2900[];
__declspec(section ".data") extern f32 lbl_80385AF8;
__declspec(section ".data") extern f32 lbl_80385B00;
extern void fn_6_11B9C(s32, f32, f32);

void fn_6_FA40(S_fn_6_FA40_0 *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 var_f1;
    s32 tmod;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r29_3;
    s32 temp_r29_4;
    s32 temp_r30;
    s32 temp_r3_22;
    s32 temp_r3_4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 var_r29;
    s32 var_r5;
    s8 temp_r3_6;
    u32 temp_r3;
    u8 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r4;
    u8 temp_r0;
    u8 temp_r0_10;
    u8 temp_r0_11;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r3_11;
    u8 temp_r3_13;
    u8 temp_r3_14;
    u8 temp_r3_16;
    u8 temp_r3_17;
    u8 temp_r3_18;
    u8 temp_r3_19;
    u8 temp_r3_20;
    u8 temp_r3_21;
    u8 temp_r3_5;
    u8 temp_r3_7;
    u8 temp_r3_8;
    u8 temp_r3_9;
    u8 temp_r4_10;
    u8 temp_r4_11;
    u8 temp_r4_12;
    u8 temp_r4_13;
    u8 temp_r4_14;
    u8 temp_r4_15;
    u8 temp_r4_3;
    u8 temp_r4_5;
    u8 temp_r4_6;
    u8 temp_r4_7;
    u8 temp_r4_9;
    void *temp_r29_5;
    void *temp_r3_10;
    void *temp_r3_12;
    void *temp_r3_15;

    temp_r4 = (u32 *)arg0->f_1D4;
    if (temp_r4 != NULL) {
        temp_r3 = M2C_FIELD(temp_r4, u32 *, 0);
        if (temp_r3 != 0U) {
            if ((s32) arg0->f_088 == 2) {
                fn_8_4144((s32) temp_r3, 0, 0, 0);
                fn_8_4174(*(u32 *)arg0->f_1D4, 0, 0);
            } else {
                temp_r5 = *(s16 *) ((u8 *) M2C_FIELD(temp_r4, s32 *, 0x10) + ((arg0->f_098 * 16) + 2)) - 1;
                if ((s32) arg0->f_090 >= temp_r5) {
                    fn_8_4144((s32) temp_r3, 0, temp_r5, 0);
                    fn_8_4174(*(u32 *)arg0->f_1D4, 0, 0);
                    if (((s32) arg0->f_088 != 1) && (arg0->f_098 == 0)) {
                        arg0->f_0B8 = lbl_6_rodata_790;
                    }
                    arg0->f_088 = 1;
                }
            }
            arg0->f_090 = fn_8_40D0(*(u32 *)arg0->f_1D4, 0);
        }
    }
    if ((s32) arg0->f_088 == 1) {
        temp_f1 = arg0->f_0B8 + (lbl_80385B00 / lbl_6_rodata_87C);
        arg0->f_0B8 = temp_f1;
        if (temp_f1 > lbl_6_rodata_79C) {
            arg0->f_0B8 = lbl_6_rodata_79C;
        }
    }
    temp_r3_2 = &arg0->f_0B0[(s32) (lbl_6_rodata_970 * (lbl_6_rodata_974 / lbl_80385AF8))];
    arg0->f_0B0 = temp_r3_2;
    temp_f2 = fn_8015EFD0((s32) temp_r3_2, lbl_6_rodata_974, lbl_6_rodata_970);
    arg0->f_0B4 = (temp_f2 * lbl_6_rodata_84C) + lbl_6_rodata_84C;
    arg0->f_05C += lbl_80385B00;
    temp_f1_2 = arg0->f_06C;
    if (temp_f1_2 != lbl_6_rodata_790) {
        temp_f0 = temp_f1_2 - lbl_80385B00;
        arg0->f_06C = temp_f0;
        if (temp_f0 < lbl_6_rodata_790) {
            arg0->f_06C = lbl_6_rodata_790;
        }
    }
    temp_f2 = arg0->f_060;
    var_f1 = lbl_6_rodata_790;
    if (temp_f2 != var_f1) {
        temp_f0_2 = temp_f2 - lbl_80385B00;
        arg0->f_060 = temp_f0_2;
        if (temp_f0_2 < var_f1) {
            arg0->f_060 = var_f1;
        }
    }
    if ((s32) arg0->f_10C != 0) {
        var_f1 = arg0->f_124;
        arg0->f_124 = var_f1 + lbl_80385B00;
    }
    temp_r0 = arg0->f_050;
    switch (temp_r0) {                              /* switch 1 */
    case 0x2:                                       /* switch 1 */
        if (((u8) M2C_FIELD(lbl_802A2D0C, u8 *, 4) != 0) && (fn_800A0DEC((s32) lbl_802A2D0C) != 5)) {
            arg0->f_053 = 1;
            fn_800A0E08(0xAU);
            fn_800A0E4C(1, -1);
        }
        arg0->f_050 = 5;
        /* fallthrough */
    case 0x5:                                       /* switch 1 */
        temp_r0_2 = arg0->f_0AC;
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 10:                                    /* switch 2 */
            arg0->f_050 = 0x43;
            break;
        case 11:                                    /* switch 2 */
            arg0->f_088 = 1;
            arg0->f_050 = 0x48;
            break;
        case 12:                                    /* switch 2 */
            arg0->f_050 = 0x4B;
            break;
        case 13:                                    /* switch 2 */
            arg0->f_088 = 1;
            arg0->f_050 = 0x4F;
            break;
        }
        switch ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6)) {
        case 1:
            fn_800A8DA8(0x25);
            fn_800A8D94(0U, 0U);
            break;
        default:
            fn_800A8DA8(0x18);
            fn_800A8D94(0U, 0U);
            break;
        }
        goto block_223;
    case 0x43:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            fn_6_D4AC((u8 *) arg0, 7);
            fn_6_D510((u8 *) arg0, 0);
            arg0->f_0B8 = lbl_6_rodata_790;
            arg0->f_050 = 0x45;
        }
        goto block_223;
    case 0x44:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            fn_6_D4AC((u8 *) arg0, 7);
            fn_6_D510((u8 *) arg0, 1);
            arg0->f_0B8 = lbl_6_rodata_790;
            arg0->f_050 = 0x45;
        }
        goto block_223;
    case 0x45:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            arg0->f_050 = 0x46;
            if (fn_8001CC7C() >= 0x14) {
                if ((s32) arg0->f_2FF >= fn_8001CC7C()) {
                    arg0->f_2FD = -2;
                    arg0->f_2FF = fn_8001CC7C();
                } else {
                    arg0->f_2FD = arg0->f_2FF;
                }
            } else if ((s32) arg0->f_2FF == fn_8001CC7C()) {
                arg0->f_2FD = -1;
            } else {
                if ((s32) arg0->f_2FF >= (s32) (fn_8001CC7C() + 1)) {
                    arg0->f_2FD = -2;
                    arg0->f_2FF = fn_8001CC7C() + 1;
                } else {
                    arg0->f_2FD = arg0->f_2FF;
                }
            }
            temp_r3_5 = arg0->f_13E;
            temp_r4_3 = arg0->f_2FF;
            if (((s32) temp_r4_3 < (s8) temp_r3_5) || ((s32) ((s8) temp_r3_5 + 8) <= (s32) temp_r4_3)) {
                arg0->f_13E = temp_r4_3;
            }
            temp_r29 = (fn_8001CC7C() >= 0x14) ? 1 : 2;
            if ((s32) ((s8) arg0->f_13E + 8) >= (s32) (fn_8001CC7C() + temp_r29)) {
                temp_r29_2 = (fn_8001CC7C() < 0x14) ? 0 : -1;
                temp_r3_6 = fn_8001CC7C() + (temp_r29_2 - 6);
                arg0->f_13E = (u8) temp_r3_6;
                if (temp_r3_6 < 0) {
                    arg0->f_13E = 0;
                }
            }
            M2C_FIELD(lbl_802995E0, u8 *, 0x12) = (u8) arg0->f_2FF;
        }
        goto block_223;
    case 0x46:                                      /* switch 1 */
        if (fn_6_D5D4(0, 0x100) != NULL) {
            if ((s8) arg0->f_2FD == -1) {
                fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
                arg0->f_13D = 0;
                arg0->f_050 = 0x2D;
            } else {
                fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
                if ((s8) arg0->f_2FD == -2) {
                    arg0->f_15D = 0;
                    arg0->f_050 = 0x47;
                } else {
                    if ((s32) arg0->f_2FF != (s8) M2C_FIELD(lbl_802995E0, u8 *, 0x12)) {
                        arg0->f_300 = 0;
                        arg0->f_301 = 0;
                        arg0->f_303 = 0;
                        arg0->f_302 = 0;
                        M2C_FIELD(lbl_802995E0, u8 *, 0x12) = (u8) arg0->f_2FF;
                    }
                    arg0->f_050 = 0x48;
                }
            }
        } else if (fn_6_D5D4(0, 0x200) != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_0AC = 0x1E;
            arg0->f_050 = 3;
            arg0->f_020 = (s32) fn_6_11B9C;
        } else if (fn_6_D5D4(0, 8) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            if (fn_8001CC7C() >= 0x14) {
                temp_r29_3 = fn_8001CC7C() + 1;
                arg0->f_2FF = (arg0->f_2FF + fn_8001CC7C()) % temp_r29_3;
                if ((s32) arg0->f_2FF == fn_8001CC7C()) {
                    arg0->f_2FD = -2;
                } else {
                    arg0->f_2FD = arg0->f_2FF;
                }
            } else {
                temp_r29_4 = fn_8001CC7C() + 2;
                arg0->f_2FF = (arg0->f_2FF + (fn_8001CC7C() + 1)) % temp_r29_4;
                if ((s32) arg0->f_2FF == fn_8001CC7C()) {
                    arg0->f_2FD = -1;
                } else {
                    if ((s32) arg0->f_2FF == (s32) (fn_8001CC7C() + 1)) {
                        arg0->f_2FD = -2;
                    } else {
                        arg0->f_2FD = arg0->f_2FF;
                    }
                }
            }
            temp_r4_5 = arg0->f_13E;
            temp_r3_7 = arg0->f_2FF;
            if ((s32) temp_r3_7 < (s8) temp_r4_5) {
                arg0->f_13E = temp_r3_7;
            } else if ((s32) temp_r3_7 >= (s32) ((s8) temp_r4_5 + 8)) {
                arg0->f_13E = temp_r3_7 - 7;
            }
        } else if (fn_6_D5D4(0, 4) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            if (fn_8001CC7C() == 0x14) {
                temp_r5_2 = fn_8001CC7C() + 1;
                tmod = arg0->f_2FF + 1;
                arg0->f_2FF = tmod;
                arg0->f_2FF = (u8) tmod % temp_r5_2;
                if ((s32) arg0->f_2FF == fn_8001CC7C()) {
                    arg0->f_2FD = -2;
                } else {
                    arg0->f_2FD = arg0->f_2FF;
                }
            } else {
                temp_r5_3 = fn_8001CC7C() + 2;
                tmod = arg0->f_2FF + 1;
                arg0->f_2FF = tmod;
                arg0->f_2FF = (u8) tmod % temp_r5_3;
                if ((s32) arg0->f_2FF == fn_8001CC7C()) {
                    arg0->f_2FD = -1;
                } else {
                    if ((s32) arg0->f_2FF == (s32) (fn_8001CC7C() + 1)) {
                        arg0->f_2FD = -2;
                    } else {
                        arg0->f_2FD = arg0->f_2FF;
                    }
                }
            }
            temp_r4_9 = arg0->f_13E;
            temp_r3_8 = arg0->f_2FF;
            if ((s32) temp_r3_8 < (s8) temp_r4_9) {
                arg0->f_13E = temp_r3_8;
            } else if ((s32) temp_r3_8 >= (s32) ((s8) temp_r4_9 + 8)) {
                arg0->f_13E = temp_r3_8 - 7;
            }
        } else if (fn_6_D5D4(0, 0x800) != NULL) {
            if (fn_8001CC7C() < 0x14) {
                fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
                arg0->f_13D = 0;
                arg0->f_050 = 0x2D;
            } else {
                fn_80091E9C(0xF1, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            }
        }
        goto block_223;
    case 0x47:                                      /* switch 1 */
        if (fn_6_D5D4(0, 0x100) != NULL) {
            if ((s8) arg0->f_15D != 0) {
                arg0->f_300 = 0;
                arg0->f_301 = 0;
                arg0->f_303 = 0;
                arg0->f_302 = 0;
                M2C_FIELD(lbl_802995E0, u8 *, 0x12) = (u8) arg0->f_2FF;
                arg0->f_050 = 0x48;
            } else {
                arg0->f_050 = 0x46;
            }
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
        } else if ((fn_6_D5D4(0, 1) != NULL) || (fn_6_D5D4(0, 2) != NULL)) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_15D = 1 - arg0->f_15D;
        }
        goto block_223;
    case 0x48:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            fn_6_D4AC((u8 *) arg0, 7);
            fn_6_D510((u8 *) arg0, 3);
            arg0->f_0B8 = lbl_6_rodata_790;
            arg0->f_050 = 0x49;
        }
        goto block_223;
    case 0x49:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            temp_r0_8 = M2C_FIELD(fn_8001CAB4((s32) (s8) arg0->f_2FD), u8 *, 0x14);
            if ((s8) temp_r0_8 >= 0xA) {
                var_r5 = 3;
            } else {
                var_r5 = ((s8) temp_r0_8 >= 1) + 1;
            }
            arg0->f_300 %= var_r5;
            arg0->f_050 = 0x4A;
        }
        /* fallthrough */
    case 0x4A:                                      /* switch 1 */
        temp_r0_9 = M2C_FIELD(fn_8001CAB4((s32) (s8) arg0->f_2FD), u8 *, 0x14);
        if ((s8) temp_r0_9 >= 0xA) {
            var_r29 = 3;
        } else {
            var_r29 = ((s8) temp_r0_9 >= 1) + 1;
        }
        if (fn_6_D5D4(0, 0x100) != NULL) {
            fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            temp_r0_10 = arg0->f_300;
            switch ((s32) temp_r0_10) {             /* switch 3; irregular */
            case 0:                                 /* switch 3 */
                arg0->f_050 = 0x4B;
                break;
            case 1:                                 /* switch 3 */
                arg0->f_050 = 0x50;
                break;
            case 2:                                 /* switch 3 */
                arg0->f_050 = 0x54;
                break;
            }
        } else if (fn_6_D5D4(0, 0x200) != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_050 = 0x44;
        } else if (fn_6_D5D4(0, 8) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_300 = (arg0->f_300 + (var_r29 - 1)) % var_r29;
        } else if (fn_6_D5D4(0, 4) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            tmod = arg0->f_300 + 1;
            arg0->f_300 = tmod;
            arg0->f_300 = (u8) tmod % var_r29;
        }
        goto block_223;
    case 0x4B:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            fn_6_D510((u8 *) arg0, 5);
            M2C_FIELD(lbl_802995E0, s8 *, 0x1D) = 0;
            arg0->f_0B8 = lbl_6_rodata_790;
            arg0->f_301 %= ((s8) M2C_FIELD(fn_8001CAB4((s32) (s8) arg0->f_2FD), u8 *, 0x14) >= 1) + 1;
            arg0->f_050 = 0x4D;
        }
        goto block_223;
    case 0x4D:                                      /* switch 1 */
        temp_r3_10 = fn_8001CAB4((s32) (s8) arg0->f_2FD);
        temp_r29_5 = temp_r3_10;
        temp_r30 = ((s8) M2C_FIELD(temp_r3_10, u8 *, 0x13) >= 1) + 1;
        if (fn_6_D5D4(0, 0x100) != NULL) {
            fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            temp_r0_11 = arg0->f_301;
            switch ((s32) temp_r0_11) {             /* switch 4; irregular */
            case 0:                                 /* switch 4 */
                arg0->f_050 = 0x4E;
                break;
            case 1:                                 /* switch 4 */
                arg0->f_303 = M2C_FIELD(temp_r29_5, u8 *, 0x11);
                arg0->f_050 = 0x57;
                break;
            }
        } else if (fn_6_D5D4(0, 0x200) != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_050 = 0x48;
        } else if (fn_6_D5D4(0, 8) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_301 = (arg0->f_301 + (temp_r30 - 1)) % temp_r30;
        } else if (fn_6_D5D4(0, 4) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            temp_r3_11 = arg0->f_301;
            arg0->f_301 = temp_r3_11 + 1;
            arg0->f_301 = (u8) (temp_r3_11 + 1) % temp_r30;
        }
        goto block_223;
    case 0x4E:                                      /* switch 1 */
        if (fn_6_D5D4(0, 0x100) != NULL) {
            fn_80091E9C(0xEE, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            fn_8001CAB4((s32) (s8) arg0->f_2FD);
            arg0->f_050 = 0x57;
        } else if (fn_6_D5D4(0, 0x200) != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_050 = 0x4D;
        } else if (fn_6_D5D4(0, 8) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_303 = (arg0->f_303 + 2) % 3;
        } else if (fn_6_D5D4(0, 4) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            tmod = arg0->f_303 + 1;
            arg0->f_303 = tmod;
            arg0->f_303 = (u8) tmod % 3;
        }
        goto block_223;
    case 0x4F:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            fn_6_D4AC((u8 *) arg0, 7);
            fn_6_D510((u8 *) arg0, 8);
            temp_r3_12 = fn_8001CAB4((s32) (s8) arg0->f_2FD);
            M2C_FIELD(lbl_802995E0, s8 *, 0x1D) = 1;
            arg0->f_0B8 = lbl_6_rodata_790;
            temp_r3_13 = M2C_FIELD(temp_r3_12, u8 *, 0x14);
            if ((s32) arg0->f_302 >= (s8) temp_r3_13) {
                arg0->f_302 = (s8) temp_r3_13 - 1;
            }
            temp_r3_14 = arg0->f_302;
            if ((s32) temp_r3_14 < (s8) arg0->f_140) {
                arg0->f_140 = temp_r3_14;
            } else if (temp_r3_14 >= 6U) {
                arg0->f_140 = temp_r3_14 - 5;
            }
            arg0->f_050 = 0x52;
        }
        goto block_223;
    case 0x50:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            fn_6_D510((u8 *) arg0, 7);
            temp_r3_15 = fn_8001CAB4((s32) (s8) arg0->f_2FD);
            M2C_FIELD(lbl_802995E0, s8 *, 0x1D) = 1;
            arg0->f_0B8 = lbl_6_rodata_790;
            temp_r3_16 = M2C_FIELD(temp_r3_15, u8 *, 0x14);
            if ((s32) arg0->f_302 >= (s8) temp_r3_16) {
                arg0->f_302 = (s8) temp_r3_16 - 1;
            }
            temp_r3_17 = arg0->f_302;
            if ((s32) temp_r3_17 < (s8) arg0->f_140) {
                arg0->f_140 = temp_r3_17;
            } else if (temp_r3_17 >= 6U) {
                arg0->f_140 = temp_r3_17 - 5;
            }
            arg0->f_050 = 0x52;
        }
        goto block_223;
    case 0x52:                                      /* switch 1 */
        if (fn_6_D5D4(0, 0x100) != NULL) {
            fn_80091E9C(0xDF, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_050 = 0x53;
        } else if (fn_6_D5D4(0, 0x200) != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_050 = 0x48;
        } else if (fn_6_D5D4(0, 8) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            temp_r3_18 = M2C_FIELD(fn_8001CAB4((s32) (s8) arg0->f_2FD), u8 *, 0x14);
            if ((s8) temp_r3_18 != 0) {
                arg0->f_302 = (arg0->f_302 + ((s8) temp_r3_18 - 1)) % (s8) temp_r3_18;
                temp_r4_11 = arg0->f_140;
                temp_r3_19 = arg0->f_302;
                if ((s32) temp_r3_19 < (s8) temp_r4_11) {
                    arg0->f_140 = temp_r3_19;
                } else if ((s32) temp_r3_19 >= (s32) ((s8) temp_r4_11 + 6)) {
                    arg0->f_140 = temp_r3_19 - 5;
                }
            }
        } else if (fn_6_D5D4(0, 4) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            temp_r3_20 = M2C_FIELD(fn_8001CAB4((s32) (s8) arg0->f_2FD), u8 *, 0x14);
            if ((s8) temp_r3_20 != 0) {
                tmod = arg0->f_302 + 1;
            arg0->f_302 = tmod;
            arg0->f_302 = (u8) tmod % (s8) temp_r3_20;
                temp_r4_13 = arg0->f_140;
                temp_r3_21 = arg0->f_302;
                if ((s32) temp_r3_21 < (s8) temp_r4_13) {
                    arg0->f_140 = temp_r3_21;
                } else if ((s32) temp_r3_21 >= (s32) ((s8) temp_r4_13 + 6)) {
                    arg0->f_140 = temp_r3_21 - 5;
                }
            }
        }
        goto block_223;
    case 0x53:                                      /* switch 1 */
        if (fn_6_D5D4(0, 0x100) != NULL) {
            fn_80091E9C(0xEE, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_050 = 0x57;
        } else if (fn_6_D5D4(0, 0x200) != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_050 = 0x52;
        } else if (fn_6_D5D4(0, 8) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_303 = (arg0->f_303 + 2) % 3;
        } else if (fn_6_D5D4(0, 4) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            tmod = arg0->f_303 + 1;
            arg0->f_303 = tmod;
            arg0->f_303 = (u8) tmod % 3;
        }
        goto block_223;
    case 0x54:                                      /* switch 1 */
        if ((s32) arg0->f_088 == 1) {
            fn_6_D510((u8 *) arg0, 0xA);
            M2C_FIELD(lbl_802995E0, s8 *, 0x1D) = 2;
            arg0->f_0B8 = lbl_6_rodata_790;
            arg0->f_050 = 0x56;
        }
        goto block_223;
    case 0x56:                                      /* switch 1 */
        if (fn_6_D5D4(0, 0x100) != NULL) {
            fn_80091E9C(0xEE, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_050 = 0x57;
        } else if (fn_6_D5D4(0, 0x200) != NULL) {
            fn_80091E9C(0xED, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_050 = 0x48;
        } else if (fn_6_D5D4(0, 8) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            arg0->f_303 = (arg0->f_303 + 2) % 3;
        } else if (fn_6_D5D4(0, 4) != NULL) {
            fn_80091E9C(0xE0, 0, 0, 0, lbl_6_rodata_79C, lbl_6_rodata_790);
            tmod = arg0->f_303 + 1;
            arg0->f_303 = tmod;
            arg0->f_303 = (u8) tmod % 3;
        }
        goto block_223;
    case 0x2D:                                      /* switch 1 */
        arg0->f_13C = 0x2D;
        arg0->f_050 = 0x30;
        /* fallthrough */
    case 0x30:                                      /* switch 1 */
        temp_r3_22 = fn_6_4084((s32) arg0, 1, 0);
        switch (temp_r3_22) {                       /* switch 5; irregular */
        case 0x32:                                  /* switch 5 */
            ((S_E60 *) ((u8 *) arg0 + 0x2FF))[(s8) arg0->f_13D].b[0] = (s8) (fn_8001CC7C() - 1);
            /* fallthrough */
        case 0x33:                                  /* switch 5 */
            arg0->f_050 = 0x44;
            break;
        }
        goto block_223;
    case 0x57:                                      /* switch 1 */
        arg0->f_060 = lbl_6_rodata_978;
        fn_800A0E08(0x1EU);
        fn_6_D510((u8 *) arg0, 0xC);
        arg0->f_050 = 0x58;
        goto block_223;
    case 0x58:                                      /* switch 1 */
        if (((s32) arg0->f_088 == 1) && (arg0->f_060 == lbl_6_rodata_790)) {
            fn_6_11184((s32) arg0);
            M2C_FIELD(lbl_802995E0, s8 *, 0x1B) = 1;
            fn_8003CE84((s32) lbl_802B2900, (s32) arg0);
            fn_8003CFD0((s32) lbl_802B2900, (s32) arg0);
            return;
        }
        goto block_223;
    }
block_223:
    temp_r3_3 = (u32 *)arg0->f_1D4;
    if (temp_r3_3 != NULL) {
        temp_r3_4 = *temp_r3_3;
        if ((u32) temp_r3_4 != 0U) {
            fn_8_4DDC(temp_r3_4);
        }
    }
    return;
}

