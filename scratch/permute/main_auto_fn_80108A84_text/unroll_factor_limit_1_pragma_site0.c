#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_80385AF8;
extern u8 lbl_80386390[];
extern volatile u32 lbl_80386398;
extern u8 lbl_803863A0[];
extern s32 lbl_803863A4;
extern const f32 lbl_8038A008;
extern f32 lbl_8038A00C;
extern const f32 lbl_8038A010;
extern f32 lbl_8038A014;
extern const f32 lbl_8038A018;
extern f32 lbl_8038A01C;
extern const f32 lbl_8038A020;
extern const f32 lbl_8038A024;
extern const f64 lbl_8038A028;

    extern M2C_UNK __m2c_bw1;
void fn_80108A84(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 __m2c_bw1;
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f2;
    f32 var_f3;
    f32 var_f6;
    s32 var_r31;
    s32 var_r4;
    u32 var_r28;
    u32 var_r29;
    u8 *var_r30;

    *((s32 *) &var_f2) = farg1;
    var_f3 = farg2;
    var_f6 = farg5;
    temp_f29 = lbl_8038A008;
    var_r28 = 0U;
    temp_f30 = lbl_8038A014;
    var_r31 = 0;
    temp_f31 = lbl_8038A018;
loop_15:
    if (var_r28 < (u32) lbl_80386398) {
        var_r29 = 0U;
        var_r30 = lbl_80386390 + M2C_FIELD(lbl_803863A0 + var_r31, M2C_UNK *, 0);
loop_13:
        if (var_r29 < (u32) M2C_FIELD(lbl_803863A4 + var_r31, M2C_UNK *, 0)) {
            arg_sp40 = M2C_FIELD(var_r30, f32 *, 0);
            arg_sp44 = M2C_FIELD(var_r30, f32 *, 4);
            arg_sp48 = M2C_FIELD(var_r30, f32 *, 8);
            arg_sp30 = M2C_FIELD(var_r30, f32 *, 0xC);
            arg_sp34 = M2C_FIELD(var_r30, f32 *, 0x10);
            arg_sp38 = M2C_FIELD(var_r30, f32 *, 0x14);
            arg_sp20 = M2C_FIELD(var_r30, f32 *, 0x18);
            arg_sp24 = M2C_FIELD(var_r30, f32 *, 0x1C);
            arg_sp28 = M2C_FIELD(var_r30, f32 *, 0x20);
            arg_sp10 = M2C_FIELD(var_r30, f32 *, 0x24);
            arg_sp14 = M2C_FIELD(var_r30, f32 *, 0x28);
            arg_sp18 = M2C_FIELD(var_r30, f32 *, 0x2C);
            __m2c_bw1 = (fn_800FA400((u32) &arg_sp40, (u32) &arg_sp30, (u32) &arg_sp20, (u32) &arg_sp10, lbl_8038A00C, var_f2, var_f3, ((s32)0), ((s32)0), var_f6, ((s32)0), ((s32)0)));
            M2C_FIELD(var_r30, f32 *, 0x34) = (*( f32 *)(void *)&__m2c_bw1);
            var_f0 = M2C_FIELD(var_r30, f32 *, 0x30);
            var_f3 = var_f0;
            if (temp_f29 == var_f0) {
                var_f0 = lbl_8038A010;
            }
            if (temp_f29 == var_f3) {
                var_f3 = lbl_8038A010;
            }
            *((s32 *) &var_f2) = lbl_80385AF8;
            var_f6 = ((temp_f30 * var_f0) / temp_f31) / var_f2;
            temp_f0 = ((temp_f30 * var_f3) / temp_f31) / var_f2;
            if (var_f6 != temp_f0) {
                temp_f5 = M2C_FIELD(var_r30, f32 *, 0x34);
                var_r4 = 0;
                var_f3 = (f32) lbl_8038A028;
loop_8:
                var_r4 += 1;
                var_f2 = (f32) var_r4;
                temp_f0_2 = (var_f2 * (lbl_8038A020 * (((temp_f0 * temp_f0) - (var_f6 * var_f6)) / (lbl_8038A01C * temp_f5)) * (f32) var_r4)) + (var_f6 * (f32) var_r4);
                ((s32)0);
                if (temp_f0_2 != (lbl_8038A024 * temp_f5)) {
                    if (var_r4 <= 0x2710) {
                        goto loop_8;
                    }
                }
                M2C_FIELD(var_r30, f32 *, 0x34) = temp_f0_2;
                M2C_FIELD(var_r30, s32 *, 0x38) = var_r4;
            } else {
                M2C_FIELD(var_r30, s32 *, 0x38) = (s32) (lbl_8038A00C + (M2C_FIELD(var_r30, f32 *, 0x34) / var_f6));
            }
            var_r30 += 0x44;
            var_r29 += 1;
            goto loop_13;
        }
        var_r31 += 4;
        var_r28 += 1;
        goto loop_15;
    }
}
