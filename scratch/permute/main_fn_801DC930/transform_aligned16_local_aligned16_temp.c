#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 saved_reg_lr;

M2C_UNK memset(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A7C0;
__declspec(section ".data") extern M2C_UNK lbl_8037EEF0;

u32 fn_801DC930(u32 arg0) {
    M2C_UNK sp4;
    M2C_UNK sp8;
    u32 __attribute__((aligned(16))) temp_r0;
    u32 var_r3;
    u8 *temp_r4;

    memset(0, 0x1C0);
    M2C_FIELD(arg0, s32 *, 0) = 1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 1;
    M2C_FIELD(arg0, s32 *, 0x10) = 0xA;
    memset(arg0 + 0x18, 0, 0xF0, 0, 1);
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x19C) = (s32) (M2C_FIELD(arg0, s32 *, 0x19C) + 1);
    M2C_FIELD(arg0, s32 *, 0x10C) = 0;
    temp_r4 = (unsigned char *)(&lbl_8021A7C0 - 4);
    M2C_FIELD(arg0, s32 *, 0x108) = 0;
    M2C_FIELD(arg0, s32 *, 0x114) = 1;
    M2C_FIELD(arg0, s32 *, 0x110) = 0;
    M2C_FIELD(arg0, s32 *, 0x11C) = 0;
    M2C_FIELD(arg0, s32 *, 0x118) = 0;
    M2C_FIELD(arg0, s32 *, 0x124) = 1;
    M2C_FIELD(arg0, s32 *, 0x120) = 0;
    M2C_FIELD(arg0, s32 *, 0x12C) = 0;
    M2C_FIELD(arg0, s32 *, 0x128) = 0;
    M2C_FIELD(arg0, s32 *, 0x134) = 1;
    M2C_FIELD(arg0, s32 *, 0x130) = 0;
    M2C_FIELD(arg0, s32 *, 0x13C) = 0x412B;
    M2C_FIELD(arg0, s32 *, 0x138) = 0;
    M2C_FIELD(arg0, s32 *, 0x144) = 0xF4240;
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
    M2C_FIELD(arg0, s32 *, 0x14C) = 0x30D40;
    M2C_FIELD(arg0, s32 *, 0x148) = 0;
    M2C_FIELD(arg0, s32 *, 0x154) = 0xF4240;
    M2C_FIELD(arg0, s32 *, 0x150) = 0;
    M2C_FIELD(arg0, s32 *, 0x15C) = -0x412B;
    M2C_FIELD(arg0, s32 *, 0x158) = -1;
    M2C_FIELD(arg0, s32 *, 0x164) = 0xF4240;
    M2C_FIELD(arg0, s32 *, 0x160) = 0;
    M2C_FIELD(arg0, s32 *, 0x16C) = -0x412B;
    M2C_FIELD(arg0, s32 *, 0x168) = -1;
    M2C_FIELD(arg0, s32 *, 0x174) = 0xF4240;
    M2C_FIELD(arg0, s32 *, 0x170) = 0;
    M2C_FIELD(arg0, s32 *, 0x17C) = -1;
    M2C_FIELD(arg0, s32 *, 0x178) = -1;
    M2C_FIELD(arg0, s32 *, 0x184) = 0;
    M2C_FIELD(arg0, s32 *, 0x180) = 0;
    M2C_FIELD(arg0, s32 *, 0x18C) = 0;
    M2C_FIELD(arg0, s32 *, 0x188) = 0;
    M2C_FIELD(arg0, s32 *, 0x190) = 0;
    M2C_FIELD(arg0, s32 *, 0x194) = 0;
    M2C_FIELD(arg0, s32 *, 0x198) = 0;
    M2C_FIELD(arg0, s32 *, 0x19C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1A0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1A4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1A8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1AC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B8) = 0;
    M2C_STRUCT_COPY((s32) &sp4 + 4, (s32) temp_r4 + 4, 0x110);
    M2C_FIELD((&sp4 + 0x110), u16 *, 4) = (u16) M2C_FIELD((temp_r4 + 0x110), u16 *, 4);
    var_r3 = M2C_FIELD(&lbl_8037EEF0, u32 *, 4);
    if (var_r3 != 0) {
        memset(0, M2C_FIELD(&lbl_8037EEF0, s32 *, 0));
        M2C_FIELD(&lbl_8037EEF0, u32 *, 0xC) = (u32) M2C_FIELD(&lbl_8037EEF0, u32 *, 4);
        var_r3 = strlen((s32) &sp8, (s32) (u32) (u64) fn_801FA8E4(M2C_FIELD(&lbl_8037EEF0, u32 *, 4), (u32) &sp8, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
        temp_r0 = M2C_FIELD(&lbl_8037EEF0, u32 *, 0xC) + var_r3;
        M2C_FIELD(&lbl_8037EEF0, u32 *, 0xC) = temp_r0;
        M2C_FIELD(&lbl_8037EEF0, u32 *, 8) = temp_r0;
    }
    return var_r3;
}
