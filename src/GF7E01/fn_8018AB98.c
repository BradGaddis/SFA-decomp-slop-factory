#include "types.h"

M2C_UNK fn_801944B8(u32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;

u32 fn_8018AB98(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u8 sp_frame[72];
    s32 temp_r27;
    s32 temp_r26;
    s32 temp_r27_2;
    s32 temp_r26_2;
    s32 temp_r27_3;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r7;
    u32 *ptr_80301848;

#define sp8 (*(M2C_UNK *)(sp_frame + 0))
#define spC (*(s16 *)(sp_frame + 4))

    temp_r31 = M2C_FIELD(arg1, s32 *, 0);
    if ((temp_r31 < 0) || (temp_r31 >= 0x100)) {
        return 0x80000019U;
    }
    temp_r27 = temp_r31 * 4;
    ptr_80301848 = (u32 *)&lbl_80301848;
    if (*(u32 *)((u8 *)ptr_80301848 + temp_r27) == 0U) {
        return 0x80000000U;
    }
    if (temp_r31 != fn_8018CCF4(M2C_FIELD(arg1, u32 *, 8))) {
        return 0x80000014U;
    }
    temp_r26 = temp_r31 * 0x48;
    M2C_FIELD(arg1, s16 *, 0x14) = (s16) arg0;
    temp_r3_2 = fn_8018A130((s32) (s8) M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26), s8 *, 0x34), (s32) &sp8);
    if (temp_r3_2 < 0) {
        return (u32) temp_r3_2;
    }
    temp_r27_2 = OSDisableInterrupts();
    temp_r7 = *(u32 *)((u8 *)ptr_80301848 + temp_r27);
    if (temp_r7 != 0U) {
        s16 temp_spC = spC;
        s32 temp_arg0 = (s16) arg0;
        s32 temp_field = M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26), s16 *, 0x30);
        s32 temp_off = (temp_field + temp_spC) - 0x40;
        fn_80192C74((s32) temp_r7, temp_arg0 + temp_off, temp_arg0);
    }
    OSRestoreInterrupts(temp_r27_2);
    fn_801944B8(arg1);
    temp_r3_3 = fn_8018CE38((s32) M2C_FIELD(arg1, u32 *, 8), temp_r31 + 1);
    if (temp_r3_3 >= 0) {
        temp_r26_2 = temp_r3_3 * 0x48;
        temp_r3 = fn_8018A130((s32) (s8) M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26_2), s8 *, 0x34), (s32) &sp8);
        if (temp_r3 < 0) {
            return (u32) temp_r3;
        }
        temp_r27_3 = OSDisableInterrupts();
        temp_r3_4 = *(u32 *)((u8 *)&lbl_80301848 + (temp_r3_3 * 4));
        if (temp_r3_4 != 0U) {
            s16 temp_spC = spC;
            s32 temp_arg0 = (s16) arg0;
            s32 temp_field = M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r26_2), s16 *, 0x30);
            s32 temp_off = (temp_field + temp_spC) - 0x40;
            fn_80192C74((s32) temp_r3_4, temp_arg0 + temp_off, temp_arg0);
        }
        OSRestoreInterrupts(temp_r27_3);
    }
    return 0U;
}
