#include "types.h"
extern s32 fn_801D946C(void *, s32);
extern void fn_801CEB3C(u32, u32);
extern u8 lbl_8036C3E8[];

s32 fn_801DA9D4(u8 *self) {
    s32 temp_r3;
    s32 var_r0;
    s32 var_r4;

    if (fn_801D946C(self, 6) == 0) {
        var_r0 = 0;
    } else {
        temp_r3 = fn_801D946C(self, 0x33);
        if (temp_r3 == 0) {
            var_r0 = 0;
        } else {
            s32 *base = (s32 *)lbl_8036C3E8;
            if (fn_801D946C(self, 0x47) == 1) {
                var_r4 = base[0x1B8 / 4];
                var_r0 = *(s32 *)(self + 0xFD0) - *(s32 *)(self + 0xFF8);
            } else {
                var_r4 = *(s32 *)(self + 0x1008);
                var_r0 = *(s32 *)(self + 0x1004) - *(s32 *)(self + 0xFF8);
            }
            if ((s32) (var_r0 / var_r4) > temp_r3) {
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
