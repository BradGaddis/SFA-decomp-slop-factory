#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215B1C;
__declspec(section ".data") extern M2C_UNK lbl_8025FC6C;
__declspec(section ".data") extern f32 lbl_8025FD98;
extern s32 lbl_80385750;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6DC;
extern const f32 lbl_8038A6E0;
extern const f32 lbl_8038A724;
extern f32 lbl_8038A758;
extern const f32 lbl_8038A75C;
extern const f32 lbl_8038A760;
extern const f32 lbl_8038A764;

u32 fn_8011CB4C(u32 arg0) {
    u8 sp_frame[164] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u8 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp28 (*(u32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_spBC (*(s32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))

    M2C_UNK *var_r31;
    f32 *var_r5;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    s32 *var_r31_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_ctr;
    s32 var_r25;
    s32 var_r30;
    s32 var_r3;
    s32 var_r3_3;
    s32 var_r6;
    s8 var_r3_2;
    u32 temp_r3;
    u32 var_r26;
    u32 var_r27;
    u32 var_r30_2;
    u8 *var_r29;

    var_r29 = M2C_FIELD(arg0, void **, 0xC0);
    fn_80106FBC(&arg_sp50);
    var_r5 = &lbl_8025FD98;
    var_r6 = 0;
    for (var_ctr = 0; var_ctr < 5; var_ctr++) {
        if (*var_r5 <= ((f32) arg_spBC + arg_spC0)) {
            var_r3_2 = 1;
        } else {
            var_r3_2 = 0;
        }
        var_r5 += 4;
        M2C_FIELD(arg0 + (var_r6 + 0x150), M2C_UNK *, 0) = var_r3_2;
        var_r6 += 1;
    }
    var_r30 = 0;
    var_r31 = &lbl_8025FC6C;
    do {
        arg_sp10 = 0U;
        if (var_r30 != 7) {
            if (var_r30 < 7) {
                if (var_r30 < 2) {
                    if (var_r30 < 0) {

                    } else {
                        var_r3_3 = 1;
                        goto block_18;
                    }
                } else {
                    if (var_r30 < 4) {
                        var_r3_3 = 2;
                    } else {
                        var_r3_3 = 0;
                    }
block_18:
                    if ((s8) M2C_FIELD(arg0 + (var_r3_3 + 0x150), M2C_UNK *, 0) != 0) {
                        temp_f3 = M2C_FIELD(var_r29, f32 *, 0x80);
                        if (lbl_8038A6D8 != temp_f3) {
                            M2C_FIELD(var_r29, f32 *, 0x80) = (f32) (temp_f3 - (lbl_80385B08 * (lbl_8038A758 * M2C_FIELD(var_r31, f32 *, 8))));
                            if (M2C_FIELD(var_r31, f32 *, 8) > lbl_8038A6D8) {
                                if (M2C_FIELD(var_r29, f32 *, 0x80) <= lbl_8038A6D8) {
                                    M2C_FIELD(var_r29, f32 *, 0x80) = (f32) lbl_8038A6D8;
                                }
                            } else if (M2C_FIELD(var_r29, f32 *, 0x80) >= lbl_8038A6D8) {
                                M2C_FIELD(var_r29, f32 *, 0x80) = (f32) lbl_8038A6D8;
                            }
                            if (lbl_8038A6D8 == M2C_FIELD(var_r29, f32 *, 0x80)) {
                                arg_sp10 += 1;
                            }
                        }
                        temp_f3_2 = M2C_FIELD(var_r29, f32 *, 0x84);
                        if (lbl_8038A6D8 != temp_f3_2) {
                            M2C_FIELD(var_r29, f32 *, 0x84) = (f32) (temp_f3_2 - (lbl_80385B08 * (lbl_8038A758 * M2C_FIELD(var_r31, f32 *, 0xC))));
                            if (M2C_FIELD(var_r31, f32 *, 0xC) > lbl_8038A6D8) {
                                if (M2C_FIELD(var_r29, f32 *, 0x84) <= lbl_8038A6D8) {
                                    M2C_FIELD(var_r29, f32 *, 0x84) = (f32) lbl_8038A6D8;
                                }
                            } else if (M2C_FIELD(var_r29, f32 *, 0x84) >= lbl_8038A6D8) {
                                M2C_FIELD(var_r29, f32 *, 0x84) = (f32) lbl_8038A6D8;
                            }
                            if (lbl_8038A6D8 == M2C_FIELD(var_r29, f32 *, 0x84)) {
                                arg_sp10 += 1;
                            }
                        }
                    } else {
                        arg_sp40 = M2C_FIELD(var_r31, f32 *, 8);
                        arg_sp44 = M2C_FIELD(var_r31, f32 *, 0xC);
                        arg_sp48 = M2C_FIELD(var_r31, f32 *, 0x10);
                        fn_8015E8DC(var_r29 + 0x80, &arg_sp40);
                    }
                    if ((s8) arg_sp10 != 0) {
                        fn_80091E9C(0x2CU, 0U, 0U, 0U, lbl_8038A75C, lbl_8038A6D8);
                    }
                }
            } else if (var_r30 < 9) {
                M2C_FIELD(var_r29, s32 *, 0x98) = (s32) (M2C_FIELD(var_r29, s32 *, 0x98) * -1);
                M2C_FIELD(var_r29, s32 *, 0x94) = 0x8000;
                goto block_39;
            }
        } else {
block_39:
            if ((s8) M2C_FIELD(arg0, u8 *, 0x153) != 0) {
                temp_r0 = M2C_FIELD(var_r29, s32 *, 0x98);
                if (temp_r0 < 0x1DDD) {
                    M2C_FIELD(var_r29, s32 *, 0x98) = (s32) ((lbl_8038A760 * lbl_80385B08) + (f32) temp_r0);
                } else {
                    M2C_FIELD(var_r29, s32 *, 0x98) = 0x1DDD;
                }
                if (var_r30 == 8) {
                    M2C_FIELD(var_r29, s32 *, 0x98) = (s32) (M2C_FIELD(var_r29, s32 *, 0x98) * -1);
                }
            } else {
                M2C_FIELD(var_r29, s32 *, 0x98) = 0;
            }
        }
        var_r30 += 1;
        var_r29 += 0xC0;
        var_r31 += 0x14;
    } while (var_r30 < 9);
    var_r27 = arg0;
    var_r26 = 0U;
    var_r31_2 = &lbl_80385750;
    do {
        var_r3 = fn_8006F160(*var_r31_2);
        var_r30_2 = var_r27;
        arg_sp14 = var_r3 + 1;
        var_r25 = 0;
loop_61:
        if (var_r25 < arg_sp14) {
            /* add `extern f32 fn_8006F028(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3 = fn_8006F028((u32) *var_r31_2, (u32) var_r25, (u32) &arg_sp34, (u32) &arg_sp20);
            if (var_r3 >= 0) {
                temp_r0_2 = *var_r31_2;
                if (temp_r0_2 < 0x24) {
                    if (temp_r0_2 < 0x22) {

                    } else {
                        M2C_FIELD(var_r30_2, f32 *, 0xD0) = (f32) ((lbl_8038A6E0 * lbl_80385B08) + M2C_FIELD(var_r30_2, f32 *, 0xD0));
                        if (M2C_FIELD(var_r30_2, f32 *, 0xD0) > lbl_8038A764) {
                            M2C_FIELD(var_r30_2, f32 *, 0xD0) = (f32) lbl_8038A6D8;
                        }
                        temp_f2 = M2C_FIELD(var_r30_2, f32 *, 0xD0);
                        if (temp_f2 > lbl_8038A6E0) {
                            M2C_FIELD(var_r29, f32 *, 0x84) = (f32) ((lbl_8038A764 + arg_sp38) - temp_f2);
                        } else {
                            M2C_FIELD(var_r29, f32 *, 0x84) = (f32) (arg_sp38 + temp_f2);
                        }
                        var_r30_2 += 4;
                        var_r27 += 4;
                    }
                }
                var_r29 += 0xC0;
            }
            var_r25 += 1;
            goto loop_61;
        }
        var_r26 += 1;
        var_r31_2 += 4;
    } while (var_r26 < 2U);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x154) != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x155) == 0) {
            arg_sp28 = M2C_FIELD(&lbl_80215B1C, u32 *, 0);
            arg_sp2C = M2C_FIELD(&lbl_80215B1C, u32 *, 4);
            arg_sp30 = M2C_FIELD(&lbl_80215B1C, s32 *, 8);
            fn_800969D0(0x20U, (u32) &arg_sp28, M2C_FIELD(&lbl_80215B1C, u32 *, 4), M2C_FIELD(&lbl_80215B1C, u32 *, 0));
            fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x168U, (u32) &arg_sp28, 0U, 0U, 1U, lbl_8038A724);
            temp_r3 = fn_8009145C(0x47U, (u32) &arg_sp28, 0U, 0U, lbl_8038A6DC, lbl_8038A6D8);
            M2C_FIELD(arg0, u8 *, 0x155) = 1U;
            return temp_r3;
        }
        /* Duplicate return node #67. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    M2C_FIELD(arg0, u8 *, 0x155) = 0U;
    return (u32) var_r3;
}
