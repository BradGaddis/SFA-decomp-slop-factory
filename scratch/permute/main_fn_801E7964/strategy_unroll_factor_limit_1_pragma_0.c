#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_8021C000;
__declspec(section ".data") extern const f32 lbl_8021C004;
__declspec(section ".data") extern M2C_UNK lbl_80381C88;

u32 fn_801E7964(u32 arg0) {
    u16 s0;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_r4;
    u8 *var_r3;
    u8 *var_r5;
    u8 *var_r6;
    u8 temp_r8;
    u8 temp_r8_2;
    void *temp_r7;
    u32 b0;
    u8 temp_r8_3;

    M2C_FIELD(&lbl_80381C88, u32 *, 0x50) = arg0;
    M2C_FIELD(&lbl_80381C88, s32 *, 0x4C) = (s32) (arg0 + 0x1000);
    M2C_FIELD(&lbl_80381C88, s32 *, 0x48) = (s32) (arg0 + 0x2000);
    fn_801E865C(M2C_BITWISE(f32, fn_801E87E4((u32) ((u8 *)&lbl_80381C88 + 0x254), (u32) ((u8 *)&lbl_80381C88 + 0x154), (u32) ((u8 *)&lbl_80381C88 + 0x54))), ((s32)0), ((s32)0), ((s32)0));
    var_r4 = 0;
    var_r3 = (u8 *)&lbl_80381C88 + 0x254;
    var_r5 = (u8 *)&lbl_80381C88 + 0x154;
    var_r6 = (u8 *)&lbl_80381C88 + 0x54;
    temp_r7 = (u8 *)&lbl_80381C88 + 0x24;
    var_ctr = 0x100;
    do {
        temp_r11 = var_r4 + 4;
        temp_r10 = var_r4 + 8;
        temp_r9 = var_r4 + 0xC;
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, u32 *, 0x50) + temp_r11, M2C_UNK *, 0) = M2C_FIELD(&lbl_80381C88, f32 *, 0x24) * (f32) M2C_FIELD(var_r3, M2C_UNK *, 0);
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, u32 *, 0x50) + temp_r10, M2C_UNK *, 0) = M2C_FIELD(temp_r7, f32 *, 0xC) * (f32) M2C_FIELD(var_r3, M2C_UNK *, 0);
        temp_r8 = *var_r3;
        var_r3 += 1;
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, u32 *, 0x50) + temp_r9, M2C_UNK *, 0) = M2C_FIELD(temp_r7, f32 *, 0x18) * (f32) temp_r8;
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, u32 *, 0x50) + var_r4, M2C_UNK *, 0) = lbl_8021C000;
        var_r4 += 0x10;
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, s32 *, 0x4C) + temp_r11, M2C_UNK *, 0) = M2C_FIELD(temp_r7, f32 *, 4) * ((f32) M2C_FIELD(var_r5, M2C_UNK *, 0) - lbl_8021C004);
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, s32 *, 0x4C) + temp_r10, M2C_UNK *, 0) = M2C_FIELD(temp_r7, f32 *, 0x10) * ((f32) M2C_FIELD(var_r5, M2C_UNK *, 0) - lbl_8021C004);
        temp_r8_2 = *var_r5;
        var_r5 += 1;
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, s32 *, 0x4C) + temp_r9, M2C_UNK *, 0) = M2C_FIELD(temp_r7, f32 *, 0x1C) * ((f32) temp_r8_2 - lbl_8021C004);
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, s32 *, 0x48) + temp_r11, M2C_UNK *, 0) = M2C_FIELD(temp_r7, f32 *, 8) * ((f32) M2C_FIELD(var_r6, M2C_UNK *, 0) - lbl_8021C004);
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, s32 *, 0x48) + temp_r10, M2C_UNK *, 0) = M2C_FIELD(temp_r7, f32 *, 0x14) * ((f32) M2C_FIELD(var_r6, M2C_UNK *, 0) - lbl_8021C004);
        temp_r8_3 = *var_r6;
        var_r6 += 1;
        M2C_FIELD(M2C_FIELD(&lbl_80381C88, s32 *, 0x48) + temp_r9, M2C_UNK *, 0) = M2C_FIELD(temp_r7, f32 *, 0x20) * ((f32) temp_r8_3 - lbl_8021C004);
        var_ctr -= 1;
    } while (var_ctr != 0);
    return (u32) var_r3;
}
