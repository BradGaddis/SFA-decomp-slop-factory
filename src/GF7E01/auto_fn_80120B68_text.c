#include "types.h"

extern f32 lbl_80385B08;
extern const f32 lbl_8038A798;

void fn_80120B68(void *__restrict arg0) {
    u8 *var_r5;
    s32 var_r6;

    var_r6 = 0;
    var_r5 = M2C_FIELD(arg0, void **, 0xC0);
    goto loop_2;
block_1:
    var_r6 += 1;
    M2C_FIELD(var_r5, s32 *, 0x94) = (s32) ((lbl_8038A798 * lbl_80385B08) + (f32) M2C_FIELD(var_r5, s32 *, 0x94));
    var_r5 += 0xC0;
loop_2:
    if (var_r6 < (s8) M2C_FIELD(arg0, u8 *, 0xC4)) {
        goto block_1;
    }
    return;
}
