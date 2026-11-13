#include "types.h"

extern f32 lbl_803861BC;
extern const f32 lbl_80389948;
extern const f32 lbl_8038994C;

u32 fn_800F1134(u32 arg0) {
    f32 temp_f31;
    s32 var_r4;
    u32 var_r3;
    u32 b0;

    temp_f31 = lbl_803861BC;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + temp_f31);
    fn_800D3CE8(M2C_FIELD(arg0, void **, 4), M2C_ERROR(/* Read from unset register $r4 */));
    var_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 (**)(u32), 0xC)(arg0);
    if (var_r3 == 0) {
        goto block_10;
    }
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) ((M2C_FIELD(arg0, f32 *, 0x1C) * temp_f31) + M2C_FIELD(arg0, f32 *, 0x18));
    goto loop_3;
block_2:
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (M2C_FIELD(arg0, f32 *, 0x18) - lbl_80389948);
loop_3:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x18) == lbl_80389948) {
        goto block_2;
    }
    var_r3 = arg0;
    var_r4 = 0;
    goto loop_9;
block_5:
    M2C_FIELD(var_r3, f32 *, 0x30) = (f32) ((M2C_FIELD(var_r3, f32 *, 0x34) * temp_f31) + M2C_FIELD(var_r3, f32 *, 0x30));
    goto loop_7;
block_6:
    M2C_FIELD(var_r3, f32 *, 0x30) = (f32) (M2C_FIELD(var_r3, f32 *, 0x30) - lbl_8038994C);
loop_7:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(var_r3, f32 *, 0x30) == lbl_8038994C) {
        goto block_6;
    }
    var_r3 += 0x14;
    var_r4 += 1;
loop_9:
    if (var_r4 < (s32) M2C_FIELD(arg0, s32 *, 0x14)) {
        goto block_5;
    }
block_10:
    return var_r3;
}
