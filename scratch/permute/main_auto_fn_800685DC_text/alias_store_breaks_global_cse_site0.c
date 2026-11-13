#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2F30;
extern u32 lbl_80385B74;
extern s32 lbl_80385B78;
extern s32 lbl_80385B7C;
extern s32 lbl_80385DA8;
extern u32 lbl_80385DAC;
extern s32 lbl_80385DB0;
extern s32 lbl_80385DB4;
extern s32 lbl_80385DB8;
extern s32 lbl_80385DBC;
extern s32 lbl_80385DC0;
extern s8 lbl_80385DC4;

s32 fn_800685DC(f32 farg0) {
    M2C_UNK *var_r4;
    f32 var_f1;
    s32 var_ctr;
    u32 temp_ret;

    *((s32 *) &var_f1) = farg0;
    lbl_80385DA8 = 0;
    lbl_80385DB8 = 0;
    lbl_80385DB4 = 0;
    lbl_80385DC0 = 0;
    lbl_80385DBC = 0;
    lbl_80385DB0 = 0x140000;
    if ((u32) lbl_80385B74 == 0U) {
        goto block_3;
    }
    if ((s32) (lbl_80385B7C - lbl_80385B78) < 0x140000) {
        goto block_3;
    }
    lbl_80385DAC = lbl_80385B74 + lbl_80385B78;
    lbl_80385B78 += 0x140000;
    goto block_4;
block_3:
    temp_ret = fn_8015FFD4(0x140000);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    lbl_80385DAC = temp_ret;
block_4:
    fn_8001747C(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if ((u32) lbl_80385DAC != 0) {
        goto block_6;
    }
    return -1;
block_6:
    var_r4 = &lbl_802B2F30;
    var_ctr = 0xF;
loop_7:
    M2C_FIELD(var_r4, s32 *, 0) = 0;
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    M2C_FIELD(var_r4, s32 *, 8) = 0;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
    M2C_FIELD(var_r4, s32 *, 0x10) = 0;
    M2C_FIELD(var_r4, s32 *, 0x14) = 0;
    M2C_FIELD(var_r4, s32 *, 0x18) = 0;
    M2C_FIELD(var_r4, s32 *, 0x1C) = 0;
    M2C_FIELD(var_r4, s32 *, 0x20) = 0;
    M2C_FIELD(var_r4, s32 *, 0x24) = 0;
    M2C_FIELD(var_r4, s32 *, 0x28) = 0;
    M2C_FIELD(var_r4, s32 *, 0x2C) = 0;
    M2C_FIELD(var_r4, s32 *, 0x30) = 0;
    M2C_FIELD(var_r4, s32 *, 0x34) = 0;
    M2C_FIELD(var_r4, s32 *, 0x38) = 0;
    M2C_FIELD(var_r4, s32 *, 0x3C) = 0;
    M2C_FIELD(var_r4, s32 *, 0x40) = 0;
    M2C_FIELD(var_r4, s32 *, 0x44) = 0;
    M2C_FIELD(var_r4, s32 *, 0x48) = 0;
    M2C_FIELD(var_r4, s32 *, 0x4C) = 0;
    M2C_FIELD(var_r4, s32 *, 0x50) = 0;
    M2C_FIELD(var_r4, s32 *, 0x54) = 0;
    M2C_FIELD(var_r4, s32 *, 0x58) = 0;
    M2C_FIELD(var_r4, s32 *, 0x5C) = 0;
    M2C_FIELD(var_r4, s32 *, 0x60) = 0;
    M2C_FIELD(var_r4, s32 *, 0x64) = 0;
    M2C_FIELD(var_r4, s32 *, 0x68) = 0;
    M2C_FIELD(var_r4, s32 *, 0x6C) = 0;
    M2C_FIELD(var_r4, s32 *, 0x70) = 0;
    M2C_FIELD(var_r4, s32 *, 0x74) = 0;
    M2C_FIELD(var_r4, s32 *, 0x78) = 0;
    M2C_FIELD(var_r4, s32 *, 0x7C) = 0;
    M2C_FIELD(var_r4, s32 *, 0x80) = 0;
    M2C_FIELD(var_r4, s32 *, 0x84) = 0;
    M2C_FIELD(var_r4, s32 *, 0x88) = 0;
    M2C_FIELD(var_r4, s32 *, 0x8C) = 0;
    M2C_FIELD(var_r4, s32 *, 0x90) = 0;
    M2C_FIELD(var_r4, s32 *, 0x94) = 0;
    M2C_FIELD(var_r4, s32 *, 0x98) = 0;
    M2C_FIELD(var_r4, s32 *, 0x9C) = 0;
    M2C_FIELD(var_r4, s32 *, 0xA0) = 0;
    M2C_FIELD(var_r4, s32 *, 0xA4) = 0;
    M2C_FIELD(var_r4, s32 *, 0xA8) = 0;
    M2C_FIELD(var_r4, s32 *, 0xAC) = 0;
    M2C_FIELD(var_r4, s32 *, 0xB0) = 0;
    M2C_FIELD(var_r4, s32 *, 0xB4) = 0;
    M2C_FIELD(var_r4, s32 *, 0xB8) = 0;
    M2C_FIELD(var_r4, s32 *, 0xBC) = 0;
    var_r4 += 0xC0;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_7;
    }
    lbl_80385DC4 = 0;
    return 0;
}
