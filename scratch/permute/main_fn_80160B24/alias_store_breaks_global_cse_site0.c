#include "types.h"


void fn_80160B24(u32 arg0) {
    u16 s0;
    s32 var_r25;
    s32 var_r26;
    s32 var_r26_2;
    s32 var_r26_3;
    s32 var_r29;
    u16 temp_r0_2;
    u16 temp_r25;
    u16 temp_r27;
    u16 temp_r27_2;
    u32 temp_r3;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u32 temp_r3_9;
    u32 temp_ret;
    u32 var_r4;
    u8 temp_r0;
    u8 *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_5;
    void *temp_r3_7;
    void *temp_r3_8;
    u8 *var_r28_2;
    u8 *var_r28;
    u32 b0;

    temp_ret = fn_80169320((s32) arg0);
    *((s32 *) &temp_r3) = temp_ret;
    var_r4 = (u32) (u64) temp_ret;
    if (!temp_r3) {
        goto block_39;
    }
    temp_r0 = M2C_FIELD(temp_r3, u8 *, 8);
    if ((s32) temp_r0 >= 4) {
        goto block_26;
    }
    if ((s32) temp_r0 >= 1) {
        goto block_4;
    }
    goto block_26;
block_4:
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0xC);
    var_r26 = 0;
    temp_r25 = M2C_FIELD(temp_r3_2, u16 *, 0xA);
    var_r28 = temp_r3_2 + 0x20;
    goto loop_17;
block_5:
    temp_r3_3 = M2C_FIELD(var_r28, void **, 0x24);
    if (temp_r3_3 == NULL) {
        goto block_8;
    }
    if ((s32) M2C_FIELD(temp_r3_3, u8 *, 9) != 2) {
        goto block_21;
    }
    fn_80160030(M2C_FIELD(temp_r3_3, s32 *, 0x220));
    fn_80160030(M2C_FIELD(M2C_FIELD(var_r28, void **, 0x24), s32 *, 0x228));
block_8:
    temp_r3_4 = M2C_FIELD(var_r28, u32 *, 0x1C);
    if (temp_r3_4 == 0U) {
        goto block_10;
    }
    fn_80160030((s32) temp_r3_4);
block_10:
    if ((u8) M2C_FIELD(var_r28, u8 *, 0x1B) == 0) {
        goto block_12;
    }
    fn_80160030(M2C_FIELD(var_r28, s32 *, 0x20));
block_12:
    temp_r3_5 = M2C_FIELD(var_r28, void **, 0x24);
    if (temp_r3_5 == NULL) {
        goto block_14;
    }
    fn_80160030((s32) temp_r3_5);
block_14:
    temp_r3_6 = M2C_FIELD(var_r28, u32 *, 0x78);
    if (temp_r3_6 == 0U) {
        goto block_16;
    }
    fn_80160030((s32) temp_r3_6);
block_16:
    var_r26 += 1;
    var_r28 += 0x80;
loop_17:
    if (var_r26 < (s32) temp_r25) {
        goto block_5;
    }
    var_r4 = (u32) (u64) fn_80160030((s32) M2C_FIELD(temp_r3, void **, 0xC));
    temp_r0_2 = M2C_FIELD(temp_r3, u16 *, 8);
    if (temp_r0_2 == 0x303) {
        goto block_38;
    }
    temp_r27 = M2C_FIELD(temp_r3, u16 *, 0xA);
    if (temp_r0_2 == 0x302) {
        goto block_25;
    }
    var_r26_2 = 0;
    goto loop_24;
block_21:
    fn_80160030(M2C_FIELD(var_r28, s32 *, 0x78));
    temp_r3_7 = M2C_FIELD(var_r28, void **, 0x24);
    if ((s32) M2C_FIELD(temp_r3_7, u8 *, 9) != 2) {
        goto block_23;
    }
    fn_80160030(M2C_FIELD(temp_r3_7, s32 *, 0x220));
    fn_80160030(M2C_FIELD(M2C_FIELD(var_r28, void **, 0x24), s32 *, 0x228));
block_23:
    var_r26_2 += 1;
    var_r28 += 0x80;
loop_24:
    if (var_r26_2 < (s32) temp_r27) {
        goto block_8;
    }
block_25:
    var_r4 = (u32) (u64) fn_80160030(M2C_FIELD(temp_r3, s32 *, 0x10));
    goto block_38;
block_26:
    temp_r27_2 = M2C_FIELD(temp_r3, u16 *, 0xA);
    var_r28_2 = (unsigned char *) (temp_r3 + 0x20);
    var_r26_3 = 0;
    goto loop_37;
block_27:
    temp_r3_8 = M2C_FIELD(var_r28_2, void **, 0x24);
    if (temp_r3_8 == NULL) {
        goto block_30;
    }
    if ((s32) M2C_FIELD(temp_r3_8, u8 *, 9) != 2) {
        goto block_30;
    }
    fn_80160030(M2C_FIELD(temp_r3_8, s32 *, 0x220));
    var_r4 = (u32) (u64) fn_80160030(M2C_FIELD(M2C_FIELD(var_r28_2, void **, 0x24), s32 *, 0x228));
block_30:
    if ((u8) M2C_FIELD(temp_r3, u8 *, 9) >= 3U) {
        goto block_36;
    }
    var_r25 = 0;
    var_r29 = 0;
    goto loop_35;
block_32:
    temp_r3_9 = (unsigned int) (*(M2C_FIELD(var_r28_2, u8 ***, 0x20) + (var_r29 + 0x14)));
    if (temp_r3_9 == 0U) {
        goto block_34;
    }
    var_r4 = (u32) (u64) fn_80160030((s32) temp_r3_9);
block_34:
    var_r29 += 0x20;
    var_r25 += 1;
loop_35:
    if (var_r25 < (s32) M2C_FIELD(var_r28_2, u8 *, 0x1B)) {
        goto block_32;
    }
block_36:
    var_r26_3 += 1;
    var_r28_2 += 0x80;
loop_37:
    if (var_r26_3 < (s32) temp_r27_2) {
        goto block_27;
    }
block_38:
    fn_80169354((s32) arg0, (s32) var_r4, ((s32)0));
block_39:
    return;
}
