#include "types.h"

typedef struct S_fn_8_39DC0_0 {
    u8 pad_000[0x4];
    u8 * f_004;
} S_fn_8_39DC0_0;
extern u8 fn_8_39E9C(s32, s32, s32);
extern u8 fn_8_39F30(s32, s32, s32);
extern s32 fn_8_4D2E4(s32, s32);
extern s32 fn_8_39FC4(u8 *);

s32 fn_8_39DC0(S_fn_8_39DC0_0 *arg0, s32 arg1) {
    u8 *stackbuf[2];
    u8 *var_r31;
    u8 *var_r30;

    var_r30 = (u8 *) &arg0->f_004;
    var_r31 = arg0->f_004;
    while (var_r31 != NULL) {
        if (fn_8_39F30(fn_8_39FC4(arg0->pad_000), (s32) (var_r31 + 0xC), arg1) == 0) {
            var_r30 = var_r31;
            var_r31 = M2C_FIELD(var_r31, u8 **, 0);
        } else {
            var_r31 = M2C_FIELD(var_r31, u8 **, 4);
        }
    }
    if ((var_r30 == (u8 *) &arg0->f_004) || (fn_8_39E9C(fn_8_39FC4(arg0->pad_000), arg1, (s32) (var_r30 + 0xC)) != 0)) {
        var_r30 = (u8 *) &arg0->f_004;
    }
    stackbuf[1] = var_r30;
    if (var_r30 == (u8 *) &arg0->f_004) {
        return 0;
    }
    stackbuf[0] = var_r30;
    fn_8_4D2E4((s32) arg0, (s32) &stackbuf[0]);
    return 1;
}
