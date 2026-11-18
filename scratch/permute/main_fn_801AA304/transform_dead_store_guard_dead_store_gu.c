#include "types.h"
extern u32 fn_801AA554();
extern u32 lbl_802192E8[15];
extern f64 lbl_80297210[6];
extern u32 lbl_8035E6B4[4097];


u32 fn_801AA304(u32 arg0, u32 arg1, u32 arg2) {
    s32 var_ctr;
    s32 var_r3;
    u32 *temp_r4;
    u32 *temp_r4_2;
    u32 *temp_r4_3;
    u32 *temp_r4_4;
    u32 *temp_r4_5;
    u32 *var_r4;
    u8 *var_r27;

    fn_801A8D30();
    var_r4 = lbl_8035E6B4;
    var_r3 = 0;
    var_ctr = 0x20;
loop_1:
    if ((s32) var_r4[1] == 0) {
        goto block_10;
    }
    var_r3 += 1;
    if ((s32) var_r4[0x11] == 0) {
        goto block_10;
    }
    var_r3 += 1;
    temp_r4 = &var_r4[0x10] + 0x40;
    if ((s32) var_r4[0x21] == 0) {
        goto block_10;
    }
    var_r3 += 1;
    temp_r4_2 = temp_r4 + 0x40;
    if ((s32) temp_r4[0x11] == 0) {
        goto block_10;
    }
    var_r3 += 1;
    temp_r4_3 = temp_r4_2 + 0x40;
    if ((s32) temp_r4_2[0x11] == 0) {
        goto block_10;
    }
    var_r3 += 1;
    temp_r4_4 = temp_r4_3 + 0x40;
    if ((s32) temp_r4_3[0x11] == 0) {
        goto block_10;
    }
    var_r3 += 1;
    temp_r4_5 = temp_r4_4 + 0x40;
    if ((s32) temp_r4_4[0x11] == 0) {
        goto block_10;
    }
    var_r3 += 1;
    if ((s32) temp_r4_5[0x11] == 0) {
        goto block_10;
    }
    var_r4 = temp_r4_5 + 0x40 + 0x40;
    var_r3 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
block_10:
    if (var_r3 != 0x100) {
        goto block_12;
    }
    var_r27 = 0;
    goto block_17;
block_12:
    var_r27 = (unsigned char *)(lbl_8035E6B4 + (var_r3 << 6));
    M2C_FIELD(var_r27, s32 *, 4) = 1;
    M2C_FIELD(var_r27, f64 **, 0) = lbl_80297210;
    if (M2C_FIELD(var_r27, f64 **, 0)) M2C_FIELD(var_r27, u32 *, 0x1C) = arg0;
    M2C_FIELD(var_r27, u32 *, 0x20) = arg1;
    M2C_FIELD(var_r27, u32 *, 0x24) = arg2;
    M2C_FIELD(var_r27, u32 **, 8) = &lbl_802192E8[0xB];
    M2C_FIELD(var_r27, u32 *, 0x38) = (u32) fn_801AA554;
    M2C_FIELD(var_r27, u8 **, 0x3C) = var_r27;
    if (var_r27 != 0) {
        goto block_14;
    }
    fn_801AA8A0((s32) (lbl_802192E8 + 0x3F4));
    goto block_17;
block_14:
    if ((s32) M2C_FIELD(var_r27, s32 *, 4) != 0) {
        goto block_16;
    }
    fn_801AA8A0((s32) (lbl_802192E8 + 0x420));
    goto block_17;
block_16:
    M2C_FIELD(var_r27, s32 *, 0xC) = 0;
    M2C_FIELD(var_r27, u32 *, 0x10) = (u32) M2C_FIELD(var_r27, u32 *, 0x20);
    M2C_FIELD(var_r27, s32 *, 0x14) = 0;
    M2C_FIELD(var_r27, s32 *, 0x18) = 0;
    M2C_FIELD(var_r27, s32 *, 0x28) = 0;
    M2C_FIELD(var_r27, s32 *, 0x2C) = 0;
    M2C_FIELD(var_r27, s32 *, 0x30) = 0;
    M2C_FIELD(var_r27, s32 *, 0x34) = 0;
block_17:
    fn_801A8CE4();
    return (u32) var_r27;
}
