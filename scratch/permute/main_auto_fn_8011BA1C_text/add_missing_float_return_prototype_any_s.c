#include "types.h"
extern f64 lbl_802B2900[16];
extern u32 lbl_80385B08;
extern u32 lbl_8038A6D8;
extern u32 lbl_8038A70C;
extern u32 lbl_8038A718;
extern u32 lbl_8038A71C;
extern u32 lbl_8038A720;
extern u32 lbl_8038A724;


u32 fn_8011BA1C(u32 arg0, f32 farg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[60] __attribute__((aligned(16)));
#define arg_sp0 (*(u8* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))

    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f31;
    s32 var_r3;
    u32 *temp_r5;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 var_r0;
    u8 var_r3_2;
    u8 var_r3_3;
    u8 *temp_r4;

    var_f1 = farg0;
    temp_r4 = M2C_FIELD(arg0, u8 **, 0xD8);
    temp_r5 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u8 *)(temp_r4) != (u8 *)(temp_r5)) || ((u32) M2C_FIELD(arg0, u32 *, 0xDC) != (u32) *temp_r5)) {
        return fn_8003CFD0((u32) lbl_802B2900, arg0);
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0xB0) >> 7U) & 1) {
        var_f31 = (*( f32 *)(u8 *)&(lbl_8038A718));
    } else {
        var_f31 = (*( f32 *)(u8 *)&(lbl_8038A71C));
    }
    M2C_FIELD(arg0, u8 *, 0xC1) = 0U;
    if (((u8) M2C_FIELD(arg0, u8 *, 0xB0) >> 7U) & 1) {
        M2C_FIELD(arg0, u8 *, 0xC2) = (u8) M2C_FIELD(temp_r4, u8 *, 0xC2);
        temp_r0 = M2C_FIELD(temp_r4, u8 *, 0xC0);
        if ((s8) temp_r0 != 2) {
            if ((s8) temp_r0 < 2) {
                if ((s8) temp_r0 != 0) {
                    if ((s8) temp_r0 < 0) {

                    } else {
                        M2C_FIELD(arg0, u8 *, 0xC0) = 0U;
                    }
                } else {
                    M2C_FIELD(arg0, u8 *, 0xC1) = -1U;
                }
            } else if ((s8) temp_r0 < 4) {
                var_r3_2 = 3;
                if ((s32) M2C_FIELD(arg0, u8 *, 0xC2) == 1) {
                    var_r3_2 = 1;
                }
                M2C_FIELD(arg0, u8 *, 0xC0) = var_r3_2;
            }
        } else {
            var_r3_3 = 3;
            if ((s32) M2C_FIELD(arg0, u8 *, 0xC2) == 1) {
                var_r3_3 = 1;
            }
            M2C_FIELD(arg0, u8 *, 0xC0) = var_r3_3;
        }
    } else {
        fn_8001DA20(0U, (u32) &arg_sp30);
        fn_8015E8A8(&arg_sp30, &arg_sp30, arg0 + 0x70);
        __m2c_bw1 = (fn_8015ECE4());
        var_f1 = (*( f32 *)(u8 *)&__m2c_bw1);
        if (var_f1 < M2C_FIELD(arg0, f32 *, 0xC4)) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        M2C_FIELD(arg0, u8 *, 0xC2) = var_r0;
        if ((s8) M2C_FIELD(arg0, u8 *, 0xC2) != 0) {
            if ((s32) M2C_FIELD(arg0, u8 *, 0xC0) != 2) {
                M2C_FIELD(arg0, u8 *, 0xC0) = 1U;
            }
        } else if ((s8) M2C_FIELD(arg0, u8 *, 0xC0) != 0) {
            M2C_FIELD(arg0, u8 *, 0xC0) = 3U;
        }
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0xC0);
    if ((s8) temp_r0_2 != 2) {
        if ((s8) temp_r0_2 < 2) {
            if ((s8) temp_r0_2 != 0) {
                if ((s8) temp_r0_2 < 0) {

                } else {
                    temp_f2 = (*( f32 *)(u8 *)&(lbl_8038A6D8));
                    var_f1 = (*( f32 *)(u8 *)&(lbl_8038A720)) * (var_f31 * (*( f32 *)(u8 *)&(lbl_80385B08)));
                    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) ((M2C_FIELD(arg0, f32 *, 0xD4) * var_f1) + M2C_FIELD(arg0, f32 *, 0xD0));
                    if (M2C_FIELD(arg0, f32 *, 0xD0) > temp_f2) {
                        M2C_FIELD(arg0, f32 *, 0xD0) = temp_f2;
                        M2C_FIELD(arg0, u8 *, 0xC0) = 2U;
                        if ((s8) M2C_FIELD(arg0, u8 *, 0x114) == 0) {
                            __m2c_bw2 = (fn_8009145C(0x2BU, arg0 + 0x70, 0U, 0U, (*( f32 *)(u8 *)&(lbl_8038A70C))));
                            var_f1 = (*( f32 *)(u8 *)&__m2c_bw2);
                            M2C_FIELD(arg0, u8 *, 0x114) = 1U;
                        }
                    }
                    goto block_47;
                }
            } else if (!(((u8) M2C_FIELD(arg0, u8 *, 0xB0) >> 7U) & 1)) {
                M2C_FIELD(arg0, u8 *, 0xC1) = -1U;
            }
        } else if ((s8) temp_r0_2 < 4) {
            if (((u16) M2C_FIELD(arg0, u16 *, 8) == 0) || ((s8) M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x18), u8 *, 0xC0) == 0)) {
                temp_f4 = -var_f31;
                var_f1 = (*( f32 *)(u8 *)&(lbl_8038A724)) * (var_f31 * (*( f32 *)(u8 *)&(lbl_80385B08)));
                M2C_FIELD(arg0, f32 *, 0xD0) = (f32) -((M2C_FIELD(arg0, f32 *, 0xD4) * var_f1) - M2C_FIELD(arg0, f32 *, 0xD0));
                if (M2C_FIELD(arg0, f32 *, 0xD0) < temp_f4) {
                    M2C_FIELD(arg0, f32 *, 0xD0) = temp_f4;
                    M2C_FIELD(arg0, u8 *, 0xC0) = 0U;
                }
                M2C_FIELD(arg0, u8 *, 0x114) = 0U;
block_47:
                if (((u8) M2C_FIELD(arg0, u8 *, 0xB0) >> 7U) & 1) {
                    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0xD0);
                } else {
                    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
                    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
                    arg_sp14 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
                    fn_8001295C((s32) &arg_sp40, (s32) &arg_sp10, 4);
                    temp_f1 = (*( f32 *)(u8 *)&(lbl_8038A6D8));
                    arg_sp18 = temp_f1;
                    arg_sp1C = M2C_FIELD(arg0, f32 *, 0xD0);
                    arg_sp20 = temp_f1;
                    fn_800131C4(&arg_sp18, &arg_sp18, &arg_sp40);
                    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0xC8) + arg_sp18);
                    var_f1 = M2C_FIELD(arg0, f32 *, 0xCC);
                    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (var_f1 + arg_sp1C);
                }
            }
        }
    }
    fn_8008C92C(arg0 + 0x80, arg0 + 0xF0, arg0 + 0x108, arg0 + 0xE0, arg0, 6U, 0U, var_f1);
    var_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (var_r3 >= 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0xC1) != 0) {
            return fn_80067A14((u32) var_r3);
        }
        /* add `extern f32 fn_800679D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_800679D4((u32) var_r3);
        /* Duplicate return node #54. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
