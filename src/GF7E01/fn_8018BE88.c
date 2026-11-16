#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;
__declspec(section ".data") extern u8 lbl_80301C48;
__declspec(section ".data") extern u8 lbl_80215F78;
extern void fn_8018CE8C(u8 *, ...);
extern u8 lbl_8021C890[];

u32 fn_8018BE88(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_ctr;
    s32 var_r10;
    s32 var_r6;
    u8 *temp_r30;
    u8 *temp_r31;
    void *temp_r3_2;
    void *temp_r6;
    u8 *var_r8;
    u8 *var_r9;

    var_r6 = 0;
    temp_r0 = arg2 * 0x1E8;
    var_r9 = (u8 *)&lbl_80301C48 + temp_r0;
    M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
    temp_r5 = M2C_FIELD(var_r9, s32 *, 0);
    if (temp_r5 > 0) {
        goto block_2;
    }
    return 0x80000013U;
block_2:
    if (temp_r5 > (s32) M2C_FIELD(var_r9, s32 *, 4)) {
        goto block_16;
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
  var_r10 = 1;
     var_r8 = var_r9 + 4;
    goto loop_10;
block_4:
    temp_r5_2 = M2C_FIELD(var_r8, s32 *, 0xF8);
    temp_r6 = var_r9 + (M2C_FIELD(arg1, M2C_UNK *, 0) * 4);
    temp_r4 = M2C_FIELD(temp_r6, s32 *, 0xF8);
    if (temp_r5_2 >= temp_r4) {
        goto block_6;
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = var_r10;
    goto block_9;
block_6:
    if (temp_r5_2 != temp_r4) {
        goto block_9;
    }
    if ((s32) M2C_FIELD(((u8 *)&lbl_802FD048 + (M2C_FIELD(var_r8, s32 *, 8) * 0x48)), s32 *, 0x40) <= (s32) M2C_FIELD(((u8 *)&lbl_802FD048 + (M2C_FIELD(temp_r6, s32 *, 8) * 0x48)), s32 *, 0x40)) {
        goto block_9;
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = var_r10;
block_9:
    var_r8 += 4;
    var_r10 += 1;
loop_10:
    if (var_r10 < (s32) M2C_FIELD(var_r9, s32 *, 0)) {
        goto block_4;
    }
    temp_r3 = M2C_FIELD(arg1, M2C_UNK *, 0) * 4;
    temp_r30 = (u8 *)&lbl_80301C48 + temp_r0 + 0xF8;
    if (*(s32 *) (temp_r30 + temp_r3) > (s8) M2C_FIELD(arg0, u8 *, 0x2E)) {
        goto block_15;
    }
    temp_r31 = (u8 *)&lbl_80301C48 + temp_r0 + 8;
    temp_r24 = *(s32 *) (temp_r31 + temp_r3);
    temp_r26 = temp_r24 * 4;
    temp_r25 = OSDisableInterrupts();
    temp_r3_2 = (void *) (*((s32 *)&lbl_80301848 + temp_r24));
    if (temp_r3_2 == NULL) {
        goto block_14;
    }
    fn_80192BF0(temp_r3_2, -0x388);
    fn_80192BD4(*((s32 *)&lbl_80301848 + temp_r24));
    fn_801461C4(*((s32 *)&lbl_80301848 + temp_r24));
    *((s32 *)&lbl_80301848 + temp_r24) = 0;
    M2C_FIELD(((u8 *)&lbl_802FD048 + (temp_r24 * 0x48)), s32 *, 0x2C) = 0;
block_14:
    OSRestoreInterrupts(temp_r25);
    *(s32 *) (temp_r31 + (M2C_FIELD(arg1, M2C_UNK *, 0) * 4)) = -1;
    *(s32 *) (temp_r30 + (M2C_FIELD(arg1, M2C_UNK *, 0) * 4)) = -1;
    M2C_FIELD(var_r9, s32 *, 4) = (s32) (M2C_FIELD(var_r9, s32 *, 4) - 1);
    goto block_20;
block_15:
    fn_8018CE8C(&lbl_80215F78, (s32) (s8) M2C_FIELD(arg0, u8 *, 0x2E),
                *(s32 *) (temp_r30 + temp_r3), *(s32 *) temp_r30,
                *(s32 *) (var_r9 + 0xFC), *(s32 *) (var_r9 + 0x100));
    return 0x80000018U;
block_16:
    var_ctr = temp_r5;
    if (temp_r5 <= 0) {
        goto block_20;
    }
loop_17:
    if ((s32) M2C_FIELD(var_r9, s32 *, 8) != -1) {
        goto block_19;
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = var_r6;
    goto block_20;
block_19:
    var_r9 += 4;
    var_r6 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_17;
    }
block_20:
    return 0U;
}
