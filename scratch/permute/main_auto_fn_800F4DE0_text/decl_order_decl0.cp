#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D6DF4();

M2C_UNK fn_800D6DF4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802156B8;
extern "C" const f32 lbl_80389ACC;
extern "C" const f32 lbl_80389AE4;

extern "C" M2C_UNK fn_800D2E78(...);
extern "C" M2C_UNK fn_800D335C(...);
extern "C" void fn_800F4DE0(u32 arg0) {
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    s32 var_ctr;
    s32 var_r10;
    s32 var_r3;
    s32 var_r9;
    s32 var_r4;

    fn_800D6DF4();
    var_r9 = 0;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_80389ACC;
    var_r10 = 0;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80389ACC;
    var_r4 = 0;
    var_r3 = 0;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80389ACC;
    M2C_FIELD(arg0, M2C_UNK **, 0x2C) = &lbl_802156B8;
    M2C_FIELD(arg0, void **, 0x30) = (void *) ((u8 *)&lbl_802156B8 + 0xC);
    M2C_FIELD(arg0, void **, 0x34) = (void *) ((u8 *)&lbl_802156B8 + 0x18);
    var_ctr = 3;
    do {
        M2C_FIELD(arg0 + (var_r4 + 0xBC), M2C_UNK *, 0) = arg0 + (var_r3 + 0x38);
        var_r3 += 0x18;
        temp_r0 = ((var_r10 + 2) * 4) + 0xBC;
        M2C_FIELD(arg0 + (((var_r10 + 1) * 4) + 0xBC), M2C_UNK *, 0) = arg0 + (((var_r9 + 1) * 0xC) + 0x38);
        var_r10 += 3;
        var_r4 += 0xC;
        M2C_FIELD(arg0 + temp_r0, M2C_UNK *, 0) = arg0 + (((var_r9 + 2) * 0xC) + 0x38);
        var_r9 += 2;
        var_ctr -= 1;
    } while (var_ctr != 0);
    fn_800D335C((u32) &sp10, arg0 + 0x24, M2C_FIELD(arg0, u32 *, 4), 0x251U, 0U, 0U, 0U, 1U, lbl_80389AE4);
    sp8 = M2C_FIELD(arg0, s32 *, 0x24);
    spC = M2C_FIELD(arg0, s32 *, 0x28);
    fn_800D2E78(&sp8, arg0 + 0x8C);
}
