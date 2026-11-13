#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022749C;
__declspec(section ".data") extern M2C_UNK lbl_802274D8;
extern M2C_UNK lbl_803851E8;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;

u32 fn_800469A8(u32 arg0) {
    f32 sp24;
    M2C_UNK sp28;
    f32 sp20;
    f32 sp1C;
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    u32 var_r31;

    __typeof__(fn_80028700((s32) arg0, (s32) &sp1C, (s32) &sp10, (s32) var_r31)) __m2c_bw1;
    if (M2C_FIELD(arg0, u8 *, 0x10D) & 1) {
        goto block_2;
    }
    return (*( u32 *)(void *)&(lbl_803876A8));
block_2:
    var_r31 = 0x10;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x155) != 1) {
        goto block_4;
    }
    var_r31 = 0x19;
block_4:
    fn_800CF3D0(arg0, var_r31, arg0 + 0x40, (u32) &lbl_8022749C, 1U, lbl_803876AC);
    sp8 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    spA = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    spC = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_8001295C((s32) &sp28, (s32) &sp8, (s32) *((u8 *)&lbl_803851E8 + M2C_FIELD(arg0, u8 *, 0xAC)));
    fn_800131C4(&sp1C, &lbl_8022749C, &sp28);
    sp1C += M2C_FIELD(arg0, f32 *, 0x80);
    sp20 += M2C_FIELD(arg0, f32 *, 0x84);
    sp24 += M2C_FIELD(arg0, f32 *, 0x88);
    fn_800131C4(&sp10, &lbl_802274D8, &sp28);
    __m2c_bw1 = (fn_80028700((s32) arg0, (s32) &sp1C, (s32) &sp10, (s32) var_r31));
    return (*( u32 *)(void *)&__m2c_bw1);
}
