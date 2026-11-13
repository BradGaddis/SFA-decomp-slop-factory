#include "types.h"

M2C_UNK fn_801944B8(u32);                           /* extern */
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
    if ((temp_r31 < 0) || (temp_r31 >= 0x100)) {
        return 0x80000019U;
    }
    temp_r27 = temp_r31 * 4;
    if ((u32) *((u8 *)&lbl_80301848 + temp_r27) == 0U) {
        return 0x80000000U;
    }
    if (temp_r31 != fn_8018CCF4(M2C_FIELD(arg1, u32 *, 8))) {
        return 0x80000014U;
    }
    temp_r26 = temp_r31 * 0x48;
    M2C_FIELD(arg1, s16 *, 0x14) = (s16) arg0;
    temp_r3_2 = fn_8018A130((s32) (s8) M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26), u8 *, 0x34), (s32) &sp8);
    if (temp_r3_2 < 0) {
        return (u32) temp_r3_2;
    }
    temp_r7 = *((u8 *)&lbl_80301848 + temp_r27);
    temp_r27_2 = OSDisableInterrupts();
    if (temp_r7 != 0U) {
        fn_80192C74((s32) temp_r7, (s16) arg0 + ((M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26), s16 *, 0x30) + spC) - 0x40), (s32) (s16) arg0);
    }
    OSRestoreInterrupts(temp_r27_2);
    fn_801944B8(arg1);
    temp_r3_3 = fn_8018CE38((s32) M2C_FIELD(arg1, u32 *, 8), temp_r31 + 1);
    if (temp_r3_3 >= 0) {
        temp_r26_2 = temp_r3_3 * 0x48;
        /* add `extern f32 fn_8018A130(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_8018A130((s32) (s8) M2C_FIELD(((u8 *)&temp_r26_2 + lbl_802FD048), u8 *, 0x34), (s32) &sp8);
        if (temp_r3 < 0) {
            return (u32) temp_r3;
        }
        temp_r27_3 = OSDisableInterrupts();
        temp_r3_4 = *((u8 *)&lbl_80301848 + (temp_r3_3 * 4));
        if (temp_r3_4 != 0U) {
            fn_80192C74((s32) temp_r3_4, (s16) arg0 + ((M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26_2), s16 *, 0x30) + spC) - 0x40), (s32) (s16) arg0);
        }
        OSRestoreInterrupts(temp_r27_3);
        goto block_17;
    }
block_17:
    return 0U;
}
