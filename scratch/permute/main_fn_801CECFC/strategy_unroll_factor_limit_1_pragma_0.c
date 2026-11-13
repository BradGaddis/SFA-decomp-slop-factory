#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_801D87CC();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A3C0;
__declspec(section ".data") extern M2C_UNK lbl_8036C3D8;

u32 fn_801CECFC(u32 arg0) {
    u8 *temp_r3_2;
    u8 *temp_r3;
    s32 var_r0;
    s32 temp_r4;
    s32 temp_r3_3;

    M2C_FIELD(&lbl_8036C3D8, s32 *, 0) = 0x3598;
    M2C_FIELD(&lbl_8036C3D8, M2C_UNK **, 0xC) = &lbl_8021A3C0;
    fn_801AA4F8();
    fn_801DF584((u32) ((u8 *)&lbl_8036C3D8 + 0x10), 0U, 0x89U, M2C_ERROR(/* Read from unset register $r6 */));
    fn_801B0C68();
    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    temp_r3 = (u8 *)&lbl_8036C3D8 + 0x10;
    M2C_FIELD(temp_r3, u32 *, 0x190) = (u32) M2C_FIELD(arg0, u32 *, 0);
    M2C_FIELD(temp_r3, s32 *, 0x194) = temp_r4;
    M2C_FIELD(temp_r3, s32 *, 0x198) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x19C) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1A0) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1A4) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1A8) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x1AC) = 0;
    fn_801DB128(temp_r3 + 0x1B0, temp_r4);
    fn_801CDC98();
    temp_r3_2 = (u8 *)&lbl_8036C3D8 + 0x10;
    M2C_FIELD(temp_r3_2, s32 *, 0x1FC) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x200) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x204) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x208) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x210) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x214) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x218) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x21C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x220) = 0;
    temp_r3_3 = fn_801DB734((u32) (temp_r3_2 + 0x1C0), M2C_FIELD(arg0, u32 *, 0));
    var_r0 = 0;
    if (temp_r3_3) {
        var_r0 = temp_r3_3;
    }
    if (var_r0 != 0) {
        return (u32) var_r0;
    }
    fn_801D87CC();
    fn_801CE9D8();
    return 0U;
}
