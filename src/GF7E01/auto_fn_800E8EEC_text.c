#include "types.h"

u32 fn_800D37E8(f32);                               /* extern */
extern void fn_800E8F8C();
extern const f32 lbl_80389708;

u32 fn_800E8EEC(u32 arg0, u32 arg1, f32 *__restrict arg2, u32 arg3) {
    f32 temp_f1;
    s32 var_r3;
    u32 temp_r3;

    M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *)(&fn_800E8F8C);
    var_r3 = 1;
    M2C_FIELD(arg0, u32 *, 0x38) = arg1;
    if (M2C_FIELD(arg0, u32 *, 0x38) & 1) {
        var_r3 = -1;
    }
    M2C_FIELD(arg0, s32 *, 0x3C) = var_r3;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_80389708;
    fn_800139B8(arg0 + 0x44, arg3, 0U, 0U);
    M2C_FIELD((f32 *)arg0, f32 *, 0x68) = (f32) M2C_FIELD(arg2, f32 *, 0);
    temp_f1 = M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x6C) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(arg2, f32 *, 8);
    temp_r3 = fn_800D37E8(temp_f1);
    M2C_FIELD(arg0, u32 *, 0xA4) = temp_r3;
    M2C_FIELD(arg0, s32 *, 0xA8) = 1;
    return temp_r3;
}
