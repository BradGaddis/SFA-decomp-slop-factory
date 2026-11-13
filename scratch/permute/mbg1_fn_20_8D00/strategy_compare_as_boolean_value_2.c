#include "types.h"

extern s16 fn_20_6B00();                                   /* extern */
extern s16 fn_20_71E0();                                   /* extern */
extern s16 fn_20_79C0();                                   /* extern */
extern s16 fn_20_7EA0();                                   /* extern */
extern s16 fn_20_8340();                                   /* extern */
extern M2C_UNK fn_20_89A0();                      /* extern */
extern M2C_UNK fn_20_8C40();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_20_bss_18;

s32 fn_20_8D00(s32 arg0, s32 arg1, M2C_UNK arg_sp0) {
    s16 temp_r23;
    s16 temp_r24;
    s16 temp_r25;
    s16 temp_r26;
    s32 temp_r3;
    s32 var_r27;
    s32 var_r30;
    s32 var_r3;
    void *temp_r4;

    fn_20_89A0(&lbl_20_bss_18);
    var_r30 = 0;
    var_r27 = 0;
    goto loop_7;
block_2:
    fn_20_8C40();
    temp_r23 = fn_20_6B00();
    temp_r24 = fn_20_71E0();
    temp_r25 = fn_20_8340();
    temp_r26 = fn_20_79C0();
    var_r3 = fn_20_7EA0() + (((temp_r23 + temp_r24) - temp_r25) - temp_r26);
    if (var_r3 < 0x7FFF) {
        goto block_4;
    }
    var_r3 = 0x7FFF;
    goto block_6;
block_4:
    if (var_r3 > -0x7FFF) {
        goto block_6;
    }
    var_r3 = -0x7FFF;
block_6:
    var_r30 += 1;
    temp_r3 = M2C_FIELD(&lbl_20_bss_18, s32 *, 0x44A4) + ((s32) (var_r3 - M2C_FIELD(&lbl_20_bss_18, s32 *, 0x44A4)) / 2);
    M2C_FIELD(&lbl_20_bss_18, s32 *, 0x44A4) = temp_r3;
    M2C_FIELD(arg1 + var_r27, M2C_UNK *, 0) = (s16) temp_r3;
    var_r27 += 2;
    M2C_FIELD(&lbl_20_bss_18, s32 *, 0x364) = 0;
    M2C_FIELD(&lbl_20_bss_18, s32 *, 0x368) = 0;
loop_7:
    if ((var_r30 < arg0) != 0) {
        goto block_2;
    }
    temp_r4 = (u8 *)&lbl_20_bss_18 + 0x358;
    M2C_FIELD(&lbl_20_bss_18, s8 *, 0x358) = 0;
    M2C_FIELD(temp_r4, s8 *, 1) = 0;
    M2C_FIELD(temp_r4, s8 *, 2) = 0;
    M2C_FIELD(temp_r4, s8 *, 3) = 0;
    M2C_FIELD(temp_r4, s8 *, 4) = 0;
    M2C_FIELD(temp_r4, s8 *, 5) = 0;
    M2C_FIELD(temp_r4, s8 *, 6) = 0;
    M2C_FIELD(temp_r4, s8 *, 7) = 0;
    M2C_FIELD(temp_r4, s8 *, 8) = 0;
    return 0;
}
