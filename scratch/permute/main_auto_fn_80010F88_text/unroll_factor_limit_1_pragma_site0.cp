#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct S_auto_fn_80010F88_text_0 {
    u8 pad_000[0x6];
    u8 f_006;
    u8 pad_007[0x2D];
    s32 f_034;
    u8 pad_038[0x30];
    f32 f_068;
    u8 pad_06C[0x4];
    f32 f_070;
} S_auto_fn_80010F88_text_0;
extern "C" void fn_800A1160(...);
extern "C" void fn_800A12A8(...);
extern "C" const f32 lbl_80386C50;
extern "C" u8 lbl_802A2D0C[];

extern "C" void fn_80010F88(S_auto_fn_80010F88_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r3;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;

    var_r4 = arg1;
    var_r5 = arg2;
    var_r6 = arg3;
    var_r7 = arg4;
    var_r8 = arg5;
    var_r3 = 0;
    temp_r0 = arg0->f_034;
    if (temp_r0 < 9) {
        if (temp_r0 < 6) {
            if (temp_r0 < 2) {

            } else {
                var_r4 = 0x10;
                var_r3 = 0x10003A53;
                var_r5 = 0;
                var_r6 = 0xFF;
                var_r7 = 0xFF;
                var_r8 = 0xFF;
            }
        } else {
            var_r4 = 0x85;
            var_r5 = 0x9A;
            if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) != 2) {
                if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) < 2) {
                    if ((s32) M2C_FIELD(lbl_802A2D0C, u8 *, 6) < 1) {

                    } else {
                        var_r6 = 0;
                        var_r7 = 0x46;
                        var_r8 = 0xFF;
                    }
                }
            } else {
                var_r6 = 0xDC;
                var_r7 = 0;
                var_r8 = 0;
            }
            var_r3 = 0x10003317;
        }
    } else if (temp_r0 < 0xF) {
        if (temp_r0 < 0xC) {
            var_r4 = 0x9D;
            var_r3 = 0x10003319;
            var_r5 = 0xB7;
            var_r6 = 0xFF;
            var_r7 = 0xFF;
            var_r8 = 0xFF;
        } else {
            var_r4 = 0xE1;
            var_r3 = 0x10003318;
            var_r5 = 0x7D;
            var_r6 = 0xFF;
            var_r7 = 0xFF;
            var_r8 = 0xFF;
        }
    }
    if (var_r3 != 0) {
        fn_800A12A8(var_r3, var_r4, var_r5, var_r6, var_r7, var_r8, 0, 0, arg0->f_068, lbl_80386C50, lbl_80386C50);
    }
    temp_r0_2 = arg0->f_034;
    if (temp_r0_2 < 6) {
        if (temp_r0_2 < 4) {
            return;
        }
        fn_800A1160(0x10003A54U, 0x10, 0x167, arg0->f_070 * arg0->f_068);
    }
}
