#include "types.h"

extern M2C_UNK fn_801944B8();                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;

u32 fn_8018AB98(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    M2C_UNK sp8;
    s32 temp_r26;
    s32 temp_r26_2;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r27_3;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r7;

    u8 *spC;
    temp_r31 = M2C_FIELD(arg1, s32 *, 0);
    if (!(temp_r31 < 0)) {
        return 0x80000000U;
    }
        goto block_2;
        }
        if (temp_r31 < 0x100) {
        goto block_3;
        }
        block_2:
        return 0x80000019U;
        block_3:
        temp_r27 = temp_r31 * 4;
        if ((u32) *((u8 *)&lbl_80301848 + temp_r27) != 0U) {
        goto block_5;
block_5:
    if (temp_r31 == fn_8018CCF4(M2C_FIELD(arg1, u32 *, 8))) {
        goto block_7;
    }
    return 0x80000014U;
block_7:
    temp_r26 = temp_r31 * 0x48;
    M2C_FIELD(arg1, s16 *, 0x14) = (s16) arg0;
    temp_r3 = fn_8018A130((s32) (s8) M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26), u8 *, 0x34), (s32) &sp8);
    if (temp_r3 >= 0) {
        goto block_9;
    }
    return (u32) temp_r3;
block_9:
    temp_r7 = *((u8 *)&lbl_80301848 + temp_r27);
    temp_r27_2 = OSDisableInterrupts();
    if (temp_r7 == 0U) {
        goto block_11;
    }
    fn_80192C74((s32) temp_r7, (s16) arg0 + ((M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26), s16 *, 0x30) + spC) - 0x40), (s32) (s16) arg0);
block_11:
    OSRestoreInterrupts(temp_r27_2);
    fn_801944B8(arg1);
    temp_r3_3 = fn_8018CE38((s32) M2C_FIELD(arg1, u32 *, 8), temp_r31 + 1);
    if (temp_r3_3 < 0) {
        goto block_17;
    }
    temp_r26_2 = temp_r3_3 * 0x48;
    temp_r3_2 = fn_8018A130((s32) (s8) M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26_2), u8 *, 0x34), (s32) &sp8);
    if (temp_r3_2 >= 0) {
        goto block_14;
    }
    return (u32) temp_r3_2;
block_14:
    temp_r27_3 = OSDisableInterrupts();
    temp_r3_4 = *((u8 *)&lbl_80301848 + (temp_r3_3 * 4));
    if (temp_r3_4 == 0U) {
        goto block_16;
    }
    fn_80192C74((s32) temp_r3_4, (s16) arg0 + ((M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26_2), s16 *, 0x30) + spC) - 0x40), (s32) (s16) arg0);
block_16:
    OSRestoreInterrupts(temp_r27_3);
block_17:
    return 0U;
}
