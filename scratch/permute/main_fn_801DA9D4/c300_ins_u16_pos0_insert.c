#include "types.h"

typedef struct S_fn_801DA9D4_0 {
    u8 pad_000[0xFD0];
    u8 * f_FD0;
    u8 pad_FD4[0x24];
    u8 * f_FF8;
    u8 pad_FFC[0x8];
    u8 * f_1004;
    s32 f_1008;
} S_fn_801DA9D4_0;
extern s32 fn_801D946C(void *, s32);
extern void fn_801CEB3C(u32, u32);
extern u8 lbl_8036C3E8[];

s32 fn_801DA9D4(S_fn_801DA9D4_0 * __restrict arg0) {
    u16 s0;
    S_fn_801DA9D4_0 *self = arg0;
    s32 temp_r3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r4;

    if (fn_801D946C(self, 6) == 0) {
        var_r0 = 0;
    } else {
        temp_r3 = fn_801D946C(self, 0x33);
        if (temp_r3 == 0) {
            var_r0 = 0;
        } else {
            if (fn_801D946C(self, 0x47) == 1) {
                var_r4 = M2C_FIELD(lbl_8036C3E8, s32 *, 0x1B8);
                var_r0_2 = self->f_FD0 - self->f_FF8;
            } else {
                var_r4 = self->f_1008;
                var_r0_2 = self->f_1004 - self->f_FF8;
            }
            if ((s32) (var_r0_2 / var_r4) > temp_r3) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
        }
    }
    if (var_r0 != 0) {
        fn_801CEB3C((u32) self, 0xFF000222U);
        return 1;
    }
    return 0;
}
