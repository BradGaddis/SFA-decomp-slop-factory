#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025F9BC;
__declspec(section ".data") extern s32 lbl_8025FA5C;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6E0;
extern const f32 lbl_8038A6E4;
extern f32 lbl_8038A6EC;
extern f32 lbl_8038A6F4;
extern const f32 lbl_8038A6FC;
extern const f32 lbl_8038A73C;
extern const f32 lbl_8038A758;
extern const f32 lbl_8038A778;
extern f32 lbl_8038A77C;
extern f32 lbl_8038A780;
extern f32 lbl_8038A784;
extern const f32 lbl_8038A788;
extern const f32 lbl_8038A78C;

void fn_8011E0B8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[112] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x70))
#define arg_sp10 (*(s32 *)(sp_frame - 0x60))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0x5C))
#define arg_sp20 (*(f32 *)(sp_frame - 0x50))
#define arg_sp24 (*(f32 *)(sp_frame - 0x4C))
#define arg_sp28 (*(f32 *)(sp_frame - 0x48))
#define arg_sp30 (*(f32 *)(sp_frame - 0x40))
#define arg_sp34 (*(f32 *)(sp_frame - 0x3C))
#define arg_sp38 (*(f32 *)(sp_frame - 0x38))
#define arg_sp40 (*(f32 *)(sp_frame - 0x30))
#define arg_sp44 (*(f32 *)(sp_frame - 0x2C))
#define arg_sp48 (*(f32 *)(sp_frame - 0x28))
#define arg_sp50 (*(f32 *)(sp_frame - 0x20))
#define arg_sp54 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp58 (*(f32 *)(sp_frame - 0x18))
#define arg_sp60 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_spCC (*(s32 *)(sp_frame + 0x5C))
#define arg_spD0 (*(f32 *)(sp_frame + 0x60))

    M2C_UNK *var_r29;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f1_2;
    s32 *var_r30_2;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r4;
    s32 var_r26_2;
    s32 var_r30;
    u32 var_r26;
    u32 var_r29_2;
    u32 var_r31;
    u8 temp_r0;
    u8 *var_r28;
    u8 *var_r28_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    var_r28 = M2C_FIELD(arg0, void **, 0xC0);
    fn_8001DA20(0U, (u32) &arg_sp50);
    fn_80106FBC(&arg_sp60);
    temp_f30 = lbl_8038A6D8;
    temp_f31 = lbl_8038A6E4;
    var_r29 = &lbl_8025F9BC;
    temp_f29 = lbl_8038A6E0;
    var_r26 = arg0;
    var_r30 = 0;
    do {
        arg_sp40 = arg_sp50 - M2C_FIELD(var_r28, f32 *, 0x70);
        arg_sp44 = arg_sp54 - M2C_FIELD(var_r28, f32 *, 0x74);
        arg_sp48 = arg_sp58 - M2C_FIELD(var_r28, f32 *, 0x78);
        __m2c_bw1 = (fn_8015ECE4(arg_sp58, arg_sp54, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
        if (temp_f1 < temp_f30) {
            __m2c_bw2 = (fn_8015ECE4(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            var_f1 = -(*( f32 *)(void *)&__m2c_bw2);
        } else {
            __m2c_bw3 = (fn_8015ECE4(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw3);
        }
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (var_f1 == temp_f31) {
            M2C_FIELD(var_r26, u8 *, 0xE0) = 3U;
        } else {
            M2C_FIELD(var_r26, u8 *, 0xE0) = 5U;
        }
        temp_r0 = M2C_FIELD(var_r26, u8 *, 0xE0);
        if ((s8) temp_r0 != 4) {
            if ((s8) temp_r0 < 4) {
                if ((s8) temp_r0 < 3) {

                } else {
                    M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) ((lbl_8038A6E0 * lbl_80385B08) + M2C_FIELD(var_r26, f32 *, 0xD0));
                    if (M2C_FIELD(var_r26, f32 *, 0xD0) > lbl_8038A6EC) {
                        M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) lbl_8038A6EC;
                    }
                }
            } else if ((s8) temp_r0 < 6) {
                M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) -((lbl_8038A6E0 * lbl_80385B08) - M2C_FIELD(var_r26, f32 *, 0xD0));
                if (M2C_FIELD(var_r26, f32 *, 0xD0) < lbl_8038A6D8) {
                    M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) lbl_8038A6D8;
                }
            }
        }
        var_r30 += 1;
        M2C_FIELD(var_r28, f32 *, 0x80) = (f32) ((temp_f29 * M2C_FIELD(var_r29, f32 *, 8)) + M2C_FIELD(var_r26, f32 *, 0xD0));
        temp_f1_2 = M2C_FIELD(var_r29, f32 *, 0x1C);
        var_r29 += 0x28;
        temp_f0 = M2C_FIELD(var_r26, f32 *, 0xD0);
        var_r26 += 0x14;
        M2C_FIELD(var_r28, f32 *, 0x140) = (f32) ((temp_f29 * temp_f1_2) - temp_f0);
        var_r28 += 0x180;
    } while (var_r30 < 2);
    var_r30_2 = &lbl_8025FA5C;
    var_r29_2 = 0U;
    M2C_FIELD(var_r28, s32 *, 0x94) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x94));
    M2C_FIELD(var_r28, s32 *, 0x154) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x154));
    M2C_FIELD(var_r28, s32 *, 0x214) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x214));
    if (M2C_FIELD(var_r28, s32 *, 0x214)) M2C_FIELD(var_r28, s32 *, 0x2D4) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x2D4));
    var_r28_2 = var_r28 + 0x300;
    do {
        var_r31 = arg0;
        arg_sp10 = fn_8006F160(*var_r30_2) + 1;
        var_r26_2 = 0;
loop_55:
        if (var_r26_2 < arg_sp10) {
            if (fn_8006F028((u32) *var_r30_2, (u32) var_r26_2, (u32) &arg_sp30, (u32) &arg_sp14) >= 0) {
                temp_f4 = arg_sp50 - arg_sp30;
                temp_f2 = arg_sp54 - arg_sp34;
                arg_sp20 = temp_f4;
                arg_sp24 = temp_f2;
                arg_sp28 = arg_sp58 - arg_sp38;
                __m2c_bw4 = (fn_8015ECE4(arg_sp58, temp_f2, arg_sp54, temp_f4));
                temp_f1_3 = (*( f32 *)(void *)&__m2c_bw4);
                if (temp_f1_3 < lbl_8038A6D8) {
                    __m2c_bw5 = (fn_8015ECE4(temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                    var_f1_2 = -(*( f32 *)(void *)&__m2c_bw5);
                } else {
                    __m2c_bw6 = (fn_8015ECE4(temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                    var_f1_2 = (*( f32 *)(void *)&__m2c_bw6);
                }
                temp_r0_2 = *var_r30_2;
                if (temp_r0_2 < 0x13) {
                    if (temp_r0_2 != 0xE) {
                        if (temp_r0_2 >= 0xE) {
                            if (temp_r0_2 < 0x11) {

                            } else if (var_f1_2 < lbl_8038A77C) {
                                temp_r4 = M2C_FIELD(var_r28_2, s32 *, 0x90);
                                if (temp_r4 < 0x8000) {
                                    M2C_FIELD(var_r28_2, s32 *, 0x90) = (s32) ((lbl_8038A73C * lbl_80385B08) + (f32) temp_r4);
                                }
                            } else {
                                temp_r0_3 = M2C_FIELD(var_r28_2, s32 *, 0x90);
                                if (temp_r0_3 > 0) {
                                    M2C_FIELD(var_r28_2, s32 *, 0x90) = (s32) -((lbl_8038A73C * lbl_80385B08) - (f32) temp_r0_3);
                                }
                            }
                        }
                    } else {
                        M2C_FIELD(var_r28_2, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r28_2, u8 *, 0xB1) | 4);
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if ((((f32) arg_spCC + arg_spD0) - lbl_8038A788) == lbl_8038A6D8) {
                            temp_f2_2 = M2C_FIELD(var_r31, f32 *, 0x138);
                            if (temp_f2_2 < lbl_8038A758) {
                                M2C_FIELD(var_r31, f32 *, 0x138) = (f32) ((lbl_8038A6F4 * lbl_80385B08) + temp_f2_2);
                            }
                        } else if (M2C_FIELD(var_r31, f32 *, 0x138) > lbl_8038A6FC) {
                            M2C_FIELD(var_r31, f32 *, 0x138) = (f32) lbl_8038A6FC;
                        }
                        M2C_FIELD(var_r28_2, f32 *, 0x84) = (f32) (arg_sp34 + M2C_FIELD(var_r31, f32 *, 0x138));
                    }
                } else if (temp_r0_2 != 0x15) {
                    if (temp_r0_2 < 0x15) {
                        if (var_f1_2 < lbl_8038A780) {
                            temp_f2_3 = M2C_FIELD(var_r28_2, f32 *, 0x84);
                            if (temp_f2_3 < lbl_8038A6D8) {
                                M2C_FIELD(var_r28_2, f32 *, 0x84) = (f32) ((lbl_8038A784 * lbl_80385B08) + temp_f2_3);
                            }
                        } else {
                            temp_f2_4 = M2C_FIELD(var_r28_2, f32 *, 0x84);
                            if (temp_f2_4 > arg_sp34) {
                                M2C_FIELD(var_r28_2, f32 *, 0x84) = (f32) -((lbl_8038A784 * lbl_80385B08) - temp_f2_4);
                            }
                        }
                    }
                } else {
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if ((((f32) arg_spCC + arg_spD0) - lbl_8038A788) == lbl_8038A6D8) {
                        temp_f2_5 = M2C_FIELD(var_r31, f32 *, 0xF8);
                        if (temp_f2_5 < lbl_8038A78C) {
                            M2C_FIELD(var_r31, f32 *, 0xF8) = (f32) ((lbl_8038A78C * lbl_80385B08) + temp_f2_5);
                        }
                    } else {
                        temp_f2_6 = M2C_FIELD(var_r31, f32 *, 0xF8);
                        if (temp_f2_6 > lbl_8038A6D8) {
                            M2C_FIELD(var_r31, f32 *, 0xF8) = (f32) -((lbl_8038A78C * lbl_80385B08) - temp_f2_6);
                        }
                    }
                    M2C_FIELD(var_r28_2, f32 *, 0x80) = (f32) (arg_sp30 - M2C_FIELD(var_r31, f32 *, 0xF8));
                }
                var_r28_2 += 0xC0;
            }
            var_r31 += 4;
            var_r26_2 += 1;
            goto loop_55;
        }
        var_r29_2 += 1;
        var_r30_2 += 4;
    } while (var_r29_2 < 6U);
}
