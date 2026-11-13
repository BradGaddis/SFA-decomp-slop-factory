#include "types.h"

extern M2C_UNK fn_801E5D98();                           /* extern */
extern M2C_UNK fn_801E61A4();                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021B998;

void fn_801E4B4C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 sp8;
    s32 temp_ret_2;
    s8 temp_r25;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_3;
    void *var_r4;
    u32 temp_ret_4;

    M2C_FIELD(arg0, s32 *, 0x1D0) = (s32) M2C_FIELD(arg0, s32 *, 0x1D4);
    temp_r26 = M2C_FIELD(arg0, u32 *, 0x40);
    if (temp_r26 == 0) {
        goto block_6;
    }
    fn_801E5338((s32) arg0);
    M2C_FIELD(arg0, s32 *, 8) = 0;
    if (fn_801D7034(temp_r26) == 0) {
        goto block_9;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x170), (s32) (u32) (u64) fn_801E3E14(-0x134));
block_3:
    fn_801E6118(arg0 + 0x294);
    M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x44);
    if (temp_r3 == 0U) {
        goto block_5;
    }
    fn_801E07D8((s32) temp_r3);
block_5:
    fn_801A834C(M2C_FIELD(arg0, void **, 0x4C));
block_6:
    fn_801E420C();
    if ((u32) M2C_FIELD(arg0, u32 *, 0x40) == 0) {
        goto block_12;
    }
    temp_ret = fn_801E26F4(arg0);
    if (temp_ret == 0) {
        goto block_3;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x1BC), (s32) (u32) (u64) temp_ret);
    goto block_30;
block_9:
    fn_801E5D98(arg0);
    fn_801E0C4C((void *) arg0);
    temp_ret_2 = fn_801E0CA0((void *) arg0);
    if (temp_ret_2 == 0) {
        goto block_11;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x1E8), (s32) (u32) (u64) temp_ret_2);
    goto block_24;
block_11:
    fn_801E0C84((void *) arg0);
    fn_801DFB98((void *) arg0);
block_12:
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    if (fn_801D6684((s32) M2C_FIELD(arg0, u32 *, 0x40)) == 0) {
        goto block_14;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x214), (s32) (u32) (u64) fn_801E3E14(-0x137));
block_14:
    temp_r25 = (s8) M2C_FIELD(arg0, u8 *, 0x76);
    /* add `extern f32 fn_801E5250(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_3 = fn_801E5250((s32) arg0);
    if (temp_ret_3 != 0) {
        goto block_16;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0xF4), (s32) (u32) (u64) temp_ret_3);
    goto block_29;
block_16:
    temp_r26_2 = M2C_FIELD(arg0, u32 *, 0x40);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x76) != 0) {
        goto block_18;
    }
    if (temp_r25 == 0) {
        goto block_29;
    }
block_18:
    if (fn_801E3ED8() != 1) {
        goto block_24;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xC) != 1) {
        goto block_24;
    }
    if (fn_801D947C((void *) temp_r26_2, 6, &sp8) != 0) {
        goto block_23;
    }
    if (sp8 != 1) {
        goto block_24;
    }
    fn_801E5338((s32) arg0);
    goto block_30;
block_23:
    fn_801E5338((s32) arg0);
block_24:
    if (fn_801D6858(temp_r26_2, (u32) temp_r25) == 0) {
        goto block_28;
    }
    fn_801E3E14(-0x136);
    var_r4 = (u8 *)&lbl_8021B998 + 0x144;
    if (temp_r25 != 1) {
        goto block_27;
    }
    var_r4 = (u8 *)&lbl_8021B998 + 0x140;
block_27:
    fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x11C), (s32) var_r4);
block_28:
    fn_801E5FEC(arg0 + 0x294);
    M2C_FIELD(arg0, u8 *, 0x76) = (u8) temp_r25;
block_29:
    fn_801E5FEC(arg0 + 0x294);
    fn_801E61A4(arg0 + 0x294);
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    M2C_FIELD(arg0, s8 *, 0x75) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 1;
block_30:
    temp_ret_4 = strlen((s32) arg1, M2C_ERROR(/* Read from unset register $r4 */));
    if (temp_ret_4 <= (s32) M2C_FIELD(arg0, s32 *, 0x1BC)) {
        goto block_32;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x64), (s32) (u32) (u64) temp_ret_4);
    fn_801FA8A0(M2C_FIELD(arg0, void **, 0x1B8), (void *) arg1, M2C_FIELD(arg0, s32 *, 0x1BC));
    goto block_33;
block_32:
    fn_801FA8E4((u32) M2C_FIELD(arg0, void **, 0x1B8), arg1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
block_33:
    M2C_FIELD(arg0, s32 *, 0x1C4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1CC) = 0xFFFFF;
    M2C_FIELD(arg0, s32 *, 0x1C0) = 1;
    fn_801E093C();
    fn_801E0938();
    return;
}
