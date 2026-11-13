#include "types.h"

extern f32 lbl_80385AA8;
extern const f32 lbl_80387620;
extern f64 lbl_80387630;
extern const f64 lbl_80387638;

void fn_800428C0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[20] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))

    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f4;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s32 temp_r3_2;
    u8 *temp_r4;
    s32 var_r0;
    u8 *temp_r30;
    u8 *temp_r3;
    s32 temp_r3_3;

    f32 __m2c_bw1;
    __typeof__(fn_8004059C(arg0 + 0x17C, 0U)) __m2c_bw2;
    __typeof__(fn_80040D80((u32) &arg_sp30, temp_f1_4, ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw3;
    if (fn_80040EE0((void *) arg0) != 0U) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x74) != 0U) {
            temp_r30 = M2C_FIELD(arg0, void **, 0x80);
            temp_r3 = (unsigned char *) (fn_8003E900(M2C_FIELD(arg0, s32 *, 0x78), 2));
            temp_r4 = M2C_FIELD(arg0, void **, 0x84);
            temp_f3 = M2C_FIELD(temp_r3, f32 *, 0x314) - M2C_FIELD(temp_r4, f32 *, 8);
            temp_f2 = M2C_FIELD(temp_r3, f32 *, 0x30C) - M2C_FIELD(temp_r4, f32 *, 0);
            var_f4 = (temp_f2 * temp_f2) + (temp_f3 * temp_f3);
            if (var_f4 > lbl_80387620) {
                temp_f1 = __frsqrte(var_f4);
                temp_f1_2 = lbl_80387630 * temp_f1 * -(((f64) var_f4 * (temp_f1 * temp_f1)) - lbl_80387638);
                temp_f1_3 = lbl_80387630 * temp_f1_2 * -(((f64) var_f4 * (temp_f1_2 * temp_f1_2)) - lbl_80387638);
                var_f4 = (f32) ((f64) var_f4 * (lbl_80387630 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - lbl_80387638)));
            } else if ((lbl_80387620 > var_f4) != 0) {
                var_f4 = lbl_80385AA8;
            } else {
                arg_sp10 = var_f4;
                temp_r3_2 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
                if (temp_r3_2 != 0x7F800000) {
                    if (temp_r3_2 < 0x7F800000) {
                        if (temp_r3_2) {
                            goto block_16;
                        }
                        if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                            var_r0 = 5;
                        } else {
                            var_r0 = 3;
                        }
                    } else {
block_16:
                        var_r0 = 4;
                    }
                } else if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                if (var_r0 == 1) {
                    var_f4 = lbl_80385AA8;
                }
            }
            arg_sp24 = 0;
            temp_r3_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 4) + 0x8000;
            arg_sp20 = temp_r3_3;
            arg_sp28 = var_f4;
            ((s32)0);
            if (M2C_FIELD(temp_r30, f32 *, 0x2B0) == lbl_80387620) {
                arg_sp20 = temp_r3_3 - 0x500;
            } else {
                arg_sp20 = temp_r3_3 + 0x500;
            }
            fn_8003C754(&arg_sp14, &arg_sp20);
            M2C_FIELD(arg0, f32 *, 0x2B8) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 0) + arg_sp14);
            M2C_FIELD(arg0, f32 *, 0x2BC) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), f32 *, 0x44);
            M2C_FIELD(arg0, f32 *, 0x2C0) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 8) + arg_sp1C);
            M2C_FIELD(arg0, u32 *, 0x74) = 0U;
        }
        fn_80040BC0(arg0 + 0x110, 0);
        __m2c_bw2 = (fn_8004059C(arg0 + 0x17C, 0U));
        __m2c_bw1 = (fn_80040898((u32) &arg_sp40, arg0 + 0x2B8, (u32) M2C_FIELD(arg0, void **, 0x84), arg0 + 0x17C, (*( f32 *)(void *)&__m2c_bw2), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        temp_f1_4 = (*( f32 *)(void *)&__m2c_bw1);
        M2C_FIELD(arg0, f32 *, 0x2BC) = arg_sp44;
        __m2c_bw3 = (fn_80040D80((u32) &arg_sp30, temp_f1_4, ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        temp_f1_5 = (*( f32 *)(void *)&__m2c_bw3);
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) M2C_FIELD(arg0, f32 *, 0x2B8);
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x2BC);
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(arg0, f32 *, 0x2C0);
        M2C_FIELD(arg0, s32 *, 0x50) = arg_sp30;
        M2C_FIELD(arg0, s32 *, 0x54) = arg_sp34;
        M2C_FIELD(arg0, s32 *, 0x58) = 0;
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
        fn_80040028(arg0, 0U, temp_f1_5, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
}
