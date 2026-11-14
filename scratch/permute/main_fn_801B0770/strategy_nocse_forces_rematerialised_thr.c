#include "types.h"

f32 memset(M2C_UNK *, M2C_UNK, M2C_UNK);            /* extern */
__declspec(section ".data") extern f64 lbl_8021A028;
__declspec(section ".data") extern f64 lbl_8021A030;
__declspec(section ".data") extern M2C_UNK lbl_803662D8;
__declspec(section ".data") extern M2C_UNK lbl_8036A2D8;

u32 fn_801B0770(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    M2C_UNK sp208;
    M2C_UNK sp8;
    M2C_UNK *var_r10;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r6;
    f64 temp_f0;
    u32 temp_r5_4;
    f64 temp_f31;
    s32 temp_r11;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r11;
    s32 var_r30;
    s32 var_r5;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r9;
    s32 var_r9_2;
    u32 temp_r3_4;
    f64 temp_f30;
    u32 temp_r5_5;
    u32 temp_r7;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    void *__restrict temp_r8;
    void *__restrict temp_r8_2;

    fn_801B018C(memset(&lbl_803662D8, 0, 0x4000));
    var_r6 = &lbl_8036A2D8;
    temp_f30 = lbl_8021A030;
    temp_f31 = lbl_8021A028;
    var_r30 = 0;
loop_1:
    var_r3 = &lbl_8036A2D8;
    var_r4 = &sp208;
    var_r5 = 0;
    var_ctr = 0x10;
    do {
        if (var_r5 == var_r30) {
            M2C_FIELD(var_r4, f64 *, 0) = (f64) (temp_f30 / M2C_FIELD(var_r3, f64 *, 0));
        } else {
            M2C_FIELD(var_r4, f64 *, 0) = temp_f31;
        }
        temp_r5 = var_r5 + 1;
        temp_r3_2 = (unsigned char *)(var_r3 + 8);
        if (temp_r5 == var_r30) {
            M2C_FIELD(var_r4, f64 *, 8) = (f64) (temp_f30 / M2C_FIELD(var_r3, f64 *, 8));
        } else {
            M2C_FIELD(var_r4, f64 *, 8) = temp_f31;
        }
        temp_r5_2 = temp_r5 + 1;
        temp_r3_3 = temp_r3_2 + 8;
        if (temp_r5_2 == var_r30) {
            M2C_FIELD(var_r4, f64 *, 0x10) = (f64) (temp_f30 / M2C_FIELD(temp_r3_2, f64 *, 8));
        } else {
            M2C_FIELD(var_r4, f64 *, 0x10) = temp_f31;
        }
        temp_r5_3 = temp_r5_2 + 1;
        if (temp_r5_3 == var_r30) {
            M2C_FIELD(var_r4, f64 *, 0x18) = (f64) (temp_f30 / M2C_FIELD(temp_r3_3, f64 *, 8));
        } else {
            M2C_FIELD(var_r4, f64 *, 0x18) = temp_f31;
        }
        var_r3 = (int *)(temp_r3_3 + 8 + 8);
        var_r4 += 0x20;
        var_r5 = temp_r5_3 + 1;
        var_ctr -= 1;
    } while (var_ctr != 0);
    fn_801B0164((s32) &sp208, (s32) &sp8, var_r5, (s32) var_r6, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */));
    temp_r7 = (u32) var_r30 >> 0x1FU;
    temp_r3_4 = (var_r30 << 0x1D) - temp_r7;
    var_r10 = &sp8;
    var_r11 = 0;
    var_r6 = (M2C_UNK *) ((temp_r3_4 << 3) | (temp_r3_4 >> 0x1DU));
    var_ctr_2 = 0x20;
loop_16:
    temp_r8 = var_r6 + temp_r7;
    var_r9 = var_r30 / 8;
    temp_r5_4 = (u32) var_r9 >> 0x1FU;
    if ((((var_r9 & 1) ^ temp_r5_4) - temp_r5_4) == 0) {
        var_r8 = (s32) temp_r8 * 2;
    } else {
        var_r9 -= 1;
        var_r8 = ((s32) temp_r8 * 2) + 1;
    }
    temp_r3_5 = var_r8 + (var_r9 * 8);
    if ((temp_r3_5 < 0) || (temp_r3_5 >= 0x100)) {
loop_21:
        goto loop_21;
    }
    var_r9_2 = var_r30 / 8;
    temp_r5_5 = (u32) var_r9_2 >> 0x1FU;
    temp_r8_2 = var_r6 + temp_r7;
    *((u8 *)&lbl_803662D8 + (temp_r3_5 << 8) + var_r11) = (f32) M2C_FIELD(var_r10, f64 *, 0);
    temp_r11 = var_r11 + 4;
    if ((((var_r9_2 & 1) ^ temp_r5_5) - temp_r5_5) == 0) {
        var_r8_2 = (s32) temp_r8_2 * 2;
    } else {
        var_r9_2 -= 1;
        var_r8_2 = ((s32) temp_r8_2 * 2) + 1;
    }
    temp_r3_6 = var_r8_2 + (var_r9_2 * 8);
    if ((temp_r3_6 < 0) || (temp_r3_6 >= 0x100)) {
loop_27:
        goto loop_27;
    }
    temp_f0 = M2C_FIELD(var_r10, f64 *, 8);
    temp_r3 = (u8 *)&lbl_803662D8 + (temp_r3_6 << 8);
    var_r10 += 0x10;
    *(temp_r3 + temp_r11) = (f32) temp_f0;
    var_r11 = temp_r11 + 4;
    var_ctr_2 -= 1;
    if (var_ctr_2 == 0) {
        var_r30 += 1;
        keep the source, add -opt nocse so 0x40 is reloaded per chain {
            return (u32) temp_r3;
        }
        goto loop_1;
    }
    goto loop_16;
}
