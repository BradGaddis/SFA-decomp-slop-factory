#include "types.h"

extern M2C_UNK fn_801DAD94();                      /* extern */
__declspec(section ".data") extern s32 lbl_8037EECC;

extern void *memcpy(...);
u32 fn_801D7408(u32 arg0, u32 arg1) {
    s32 var_r28;
    u32 temp_r31;
    u32 temp_r6;
    u8 *temp_r27;
    u8 *var_r27;
    u32 b0;

    temp_r27 = M2C_FIELD(arg0, void **, 0x3C);
    temp_r6 = M2C_FIELD(arg0, u32 *, 0x40);
    if (temp_r27 != NULL) {
        goto block_2;
    }
    return 0U;
block_2:
    if ((s32) temp_r6 <= 0) {
        goto block_4;
    }
    if (temp_r6 <= 0x6B70U) {
        goto block_5;
    }
block_4:
    return 0U;
block_5:
    if ((s32) lbl_8037EECC == 0) {
        goto block_8;
    }
    if (a = (s32) lbl_8037EECC;   /* once, before the first call that uses it */ == (s32) temp_r6) {
        goto block_8;
    }
    return 0U;
block_8:
    lbl_8037EECC = (s32) temp_r6;
    fn_801DF584(temp_r27, 0, (s32) (temp_r6 >> 2U));
    temp_r31 = (s32) (temp_r27 + 0x1F) & 0xFFFFFFE0;
    M2C_FIELD(temp_r31, s32 *, 0x4C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((M2C_FIELD(arg0, s32 *, 4) + 0x1F) & 0xFFFFFFE0);
    M2C_STRUCT_COPY(temp_r31, arg0, 0x44);
    M2C_FIELD(temp_r31, s32 *, 0x44) = 1;
    M2C_FIELD(temp_r31, s32 *, 0x50) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x54) = 0;
    fn_801CE99C(temp_r31 + 0x78);
    fn_801DF584(temp_r31 + 0x90C, 0, 0x10);
    M2C_FIELD(temp_r31, s32 *, 0x90C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x910) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x914) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x918) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x91C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x920) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x924) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x928) = 1;
    M2C_FIELD(temp_r31, s32 *, 0x92C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x930) = -1;
    M2C_FIELD(temp_r31, s32 *, 0x934) = -1;
    M2C_FIELD(temp_r31, s32 *, 0x938) = -1;
    fn_801DF584(temp_r31 + 0x950, 0, 0x28);
    M2C_FIELD(temp_r31, s32 *, 0x950) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x954) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x958) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x95C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x960) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x968) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x96C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x970) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x974) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x978) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x97C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x984) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x980) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x98C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x988) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x994) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x990) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x99C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x998) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9A4) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9A0) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9AC) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9A8) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9B4) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9B0) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9BC) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9B8) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9C4) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9C0) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9CC) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9C8) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9D4) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9D0) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9DC) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x9D8) = 0;
    fn_801DF584(temp_r31 + 0x34D8, 0, 0x30);
    var_r28 = 0;
    var_r27 = (unsigned char *) (temp_r31 + 0x34D8);
loop_9:
    fn_801DBDB8(var_r27);
    var_r28 += 1;
    var_r27 += 0x20;
    if ((var_r28 < 5) != 0) {
        goto loop_9;
    }
    fn_801DBDB8(temp_r31 + 0x3578);
    fn_801CEC18(temp_r31 + 0x9F0);
    fn_801B0C68();
    fn_801B0C68();
    fn_801DAD94(temp_r31, temp_r31 + 0xD28);
    if (fn_801CD5C4(temp_r31, temp_r31 + 0x1308, arg0) == 0) {
        goto block_12;
    }
    return 0U;
block_12:
    fn_801DB5C4((s32) temp_r31, temp_r31 + 0x1F28, (void *) arg0);
    fn_801D93C0(temp_r31 + 0x34C8);
    if (fn_801DB1EC((void *) temp_r31, 3) == 0) {
        goto block_14;
    }
    return 0U;
block_14:
    M2C_FIELD(temp_r31, s32 *, 0x4C) = 1;
    M2C_FIELD(temp_r31, s32 *, 0x48) = 1;
    return temp_r31;
}
