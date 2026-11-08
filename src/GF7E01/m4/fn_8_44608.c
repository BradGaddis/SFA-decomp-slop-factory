#include "types.h"

typedef struct S_fn_8_44608_0 {
    u8 f_000;
    u8 pad_001[0x3];
    s32 f_004;
    s32 f_008;
    void * f_00C;
    s32 f_010;
    u8 pad_014[0x4];
    void * f_018;
    void * f_01C;
} S_fn_8_44608_0;
extern void * fn_8_2B64(s32, s32, s32);
extern u8 lbl_8_rodata_AB1[];

s32 fn_8_44608(S_fn_8_44608_0 *arg0) {
    s32 temp_r5;
    u8 *var_r3;

    if ((u8) M2C_FIELD(arg0, u8 *, 8) != 0) {
        return arg0->f_01C != NULL;
    }
    temp_r5 = arg0->f_010;
    if (temp_r5 == -1) {
        var_r3 = M2C_FIELD(arg0->f_018, u8 **, 8);
        if (var_r3 == NULL) {
            var_r3 = lbl_8_rodata_AB1;
        }
    } else {
        var_r3 = fn_8_2B64(M2C_FIELD(arg0->f_00C, s32 *, 4), 7, temp_r5);
    }
    return (s8) *var_r3 != 0;
}
