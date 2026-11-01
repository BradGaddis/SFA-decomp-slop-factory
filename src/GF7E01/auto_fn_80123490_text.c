#include "types.h"
extern u32 fn_80014E84();
extern u32 fn_8002010C();
extern u32 fn_8003D1D4();
extern u32 fn_801235FC(u32, f32, f32, f32, f32);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A7F0;

u32 fn_80123490(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    s16 sp8[3];
    u32 var_r31;
    u32 temp_r30;

    var_r31 = 0;
    if (arg2 != 0) {
        var_r31 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x160U);
        if (var_r31 != 0) {
            fn_8002010C(var_r31, 4U, -1U);
            temp_r30 = var_r31 + 0x40;
            M2C_FIELD(var_r31, u32 (**)(u32, f32, f32, f32, f32), 0x20) = fn_801235FC;
            M2C_FIELD(var_r31, u16 *, 6) = (u16) (M2C_FIELD(var_r31, u16 *, 6) & 0xFFFE);
            M2C_FIELD(var_r31, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
            M2C_FIELD(var_r31, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
            M2C_FIELD(var_r31, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
            M2C_FIELD(var_r31, s32 *, 0x90) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
            M2C_FIELD(var_r31, s32 *, 0x94) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
            M2C_FIELD(var_r31, s32 *, 0x98) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
            M2C_FIELD(var_r31, f32 *, 0x9C) = (f32) lbl_8038A7F0;
            M2C_FIELD(var_r31, f32 *, 0xA0) = (f32) lbl_8038A7F0;
            M2C_FIELD(var_r31, f32 *, 0xA4) = (f32) lbl_8038A7F0;
            sp8[0] = (s16) M2C_FIELD(var_r31, s32 *, 0x90);
            sp8[1] = (s16) M2C_FIELD(var_r31, s32 *, 0x94);
            sp8[2] = (s16) M2C_FIELD(var_r31, s32 *, 0x98);
            fn_80014E84(temp_r30, sp8, 2U, temp_r30 + 0x40);
            M2C_FIELD(temp_r30, s32 *, 0x68) = 0x1944;
            M2C_FIELD(var_r31, s32 *, 0x100) = (s32) M2C_FIELD(arg1, s16 *, 0x2C);
            M2C_FIELD(var_r31, s32 *, 0x104) = (s32) M2C_FIELD(arg1, s16 *, 0x38);
            M2C_FIELD(var_r31, f32 *, 0x108) = (f32) M2C_FIELD(arg1, f32 *, 0x34);
            M2C_FIELD(var_r31, f32 *, 0x10C) = (f32) M2C_FIELD(arg1, s16 *, 0x2C);
            M2C_FIELD(var_r31, u32 *, 0x110) = arg2;
            M2C_FIELD(var_r31, f32 *, 0x114) = farg0;
            M2C_FIELD(var_r31, s8 *, 0x118) = (s8) arg3;
            M2C_FIELD(var_r31, s8 *, 0x119) = (s8) arg4;
            memcpy(var_r31 + 0x120, arg1, 0x40U);
        }
    }
    return var_r31;
}
