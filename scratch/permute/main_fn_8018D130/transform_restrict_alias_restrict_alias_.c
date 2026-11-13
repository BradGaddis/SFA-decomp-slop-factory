#include "types.h"

typedef struct S_fn_8018D130_0 {
    s32 f_000;
} S_fn_8018D130_0;
extern void fn_8018CE8C(s32, s32, ...);
extern s32 lbl_80385A54;
extern u8 lbl_80216058[];
extern u8 lbl_80326960[];
extern u8 lbl_80327A60[];

s32 fn_8018D130(S_fn_8018D130_0 * __restrict arg0) {
    S_fn_8018D130_0 *self = arg0;
    s32 temp_r30;
    s32 temp_r4;
    s32 var_ctr;
    s32 var_r31;
    u8 *var_r3;
    void *temp_r29;

    var_r31 = 0x7F;
    var_r3 = lbl_80327A60 + 0x5F4;
    var_ctr = 0x80;
loop_1:
    if ((s32) *var_r3 != -1) {
        temp_r30 = var_r31 * 0xC;
        temp_r29 = lbl_80327A60 + temp_r30;
        temp_r4 = lbl_80385A54 - M2C_FIELD(M2C_FIELD(temp_r29, void **, 8), s32 *, 0xC);
        lbl_80385A54 = temp_r4;
        fn_8018CE8C((s32) lbl_80216058, temp_r4);
        *(lbl_80327A60 + temp_r30) = -1;
        M2C_FIELD((lbl_80327A60 + temp_r30), s32 *, 4) = 0;
        M2C_FIELD(temp_r29, void **, 8) = NULL;
        *(lbl_80326960 + (var_r31 * 2)) = 0;
    } else {
        var_r3 -= 0xC;
        var_r31 -= 1;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_1;
        }
    }
    if (var_r31 == -1) {
        return 0x8000001B;
    }
    return 0;
}
