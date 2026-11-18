#include "types.h"

extern f32 lbl_80385AA8;
extern const f32 lbl_80387308;
extern f64 lbl_80387310;
extern const f64 lbl_80387318;
extern f32 lbl_80387334;
extern const f32 lbl_80387338;
extern f32 lbl_8038733C;
extern const f32 lbl_80387340;
extern const f32 lbl_80387344;
extern const f32 lbl_80387348;

u32 fn_80030E34(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    f32 temp_f1;
    f32 temp_f30;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f0;
    f32 var_f1;
    f32 var_f30;
    f32 var_f3;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    f64 temp_f2_4;
    f64 temp_f2_5;
    f64 temp_f2_6;
    s32 temp_cr0_lt;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    __m2c_bw1 = (fn_80020510(farg0, farg1));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if (temp_f1 >= farg0) {
        var_f30 = lbl_80387334;
    } else {
        fn_8015E8A8(&arg_sp18, (void *) arg3, (void *) arg1);
        __m2c_bw2 = (fn_80020510(((s32)0), ((s32)0)));
        temp_f30 = (*( f32 *)(void *)&__m2c_bw2);
        temp_f6 = (farg0 * farg0) - (temp_f1 * temp_f1);
        temp_f5 = lbl_80387338 * temp_f30 * (temp_f1 * fn_8015ECBC(&arg_sp18, &arg_sp30));
        var_f0 = (temp_f5 * temp_f5) - (lbl_8038733C * temp_f6 * (-temp_f30 * temp_f30));
        temp_cr0_lt = var_f0 < lbl_80387308;
        if (temp_cr0_lt != 0) {
            var_f30 = lbl_80387334;
        } else {
            if (var_f0 > lbl_80387308) {
                temp_f2 = __frsqrte(var_f0);
                temp_f2_2 = lbl_80387310 * temp_f2 * -(((f64) var_f0 * (temp_f2 * temp_f2)) - lbl_80387318);
                temp_f2_3 = lbl_80387310 * temp_f2_2 * -(((f64) var_f0 * (temp_f2_2 * temp_f2_2)) - lbl_80387318);
                var_f3 = (f32) ((f64) var_f0 * (lbl_80387310 * temp_f2_3 * -(((f64) var_f0 * (temp_f2_3 * temp_f2_3)) - lbl_80387318)));
            } else if (temp_cr0_lt != 0) {
                var_f3 = lbl_80385AA8;
            } else {
                arg_sp14 = var_f0;
                temp_r3 = (*( s32 *)(void *)&(arg_sp14)) & 0x7F800000;
                if (temp_r3 != 0x7F800000) {
                    if (temp_r3 < 0x7F800000) {
                        if (temp_r3 != 0) {
                            goto block_18;
                        }
                        if ((*( s32 *)(void *)&(arg_sp14)) & 0x7FFFFF) {
                            var_r0 = 5;
                        } else {
                            var_r0 = 3;
                        }
                    } else {
block_18:
                        var_r0 = 4;
                    }
                } else if ((*( s32 *)(void *)&(arg_sp14)) & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                if (var_r0 == 1) {
                    var_f3 = lbl_80385AA8;
                } else {
                    var_f3 = var_f0;
                }
            }
            temp_f5_2 = -temp_f5;
            temp_f6_2 = lbl_80387340 * temp_f6;
            var_f30 = (temp_f5_2 + var_f3) / temp_f6_2;
            if (var_f0 > lbl_80387308) {
                temp_f2_4 = __frsqrte(var_f0);
                temp_f2_5 = lbl_80387310 * temp_f2_4 * -(((f64) var_f0 * (temp_f2_4 * temp_f2_4)) - lbl_80387318);
                temp_f2_6 = lbl_80387310 * temp_f2_5 * -(((f64) var_f0 * (temp_f2_5 * temp_f2_5)) - lbl_80387318);
                var_f0 = (f32) ((f64) var_f0 * (lbl_80387310 * temp_f2_6 * -(((f64) var_f0 * (temp_f2_6 * temp_f2_6)) - lbl_80387318)));
            } else if (var_f0 < lbl_80387308) {
                var_f0 = lbl_80385AA8;
            } else {
                arg_sp10 = var_f0;
                temp_r3_2 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
                if (temp_r3_2 != 0x7F800000) {
                    if (temp_r3_2 < 0x7F800000) {
                        if (temp_r3_2 != 0) {
                            goto block_36;
                        }
                        if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                            var_r0_2 = 5;
                        } else {
                            var_r0_2 = 3;
                        }
                    } else {
block_36:
                        var_r0_2 = 4;
                    }
                } else if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 2;
                }
                if (var_r0_2 == 1) {
                    var_f0 = lbl_80385AA8;
                }
            }
            var_f1 = (temp_f5_2 - var_f0) / temp_f6_2;
            if (var_f30 < lbl_80387308) {
                var_f30 = lbl_80387344;
            }
            if (var_f1 < lbl_80387308) {
                var_f1 = lbl_80387344;
            }
            if (var_f1 < var_f30) {
                var_f30 = var_f1;
            }
            if (var_f30 > lbl_80387348) {
                var_f30 = lbl_80387334;
            } else {
                fn_8015E8DC(&arg_sp18, &arg_sp30, ((s32)0));
                fn_8015E874(&arg_sp18, &arg_sp18, (void *) arg3);
                fn_8015E8A8(&arg_sp18, &arg_sp18, (void *) arg1);
                fn_8015E904((void *) arg0, &arg_sp18);
            }
        }
    }
    return (*( u32 *)(void *)&(var_f30));
}
