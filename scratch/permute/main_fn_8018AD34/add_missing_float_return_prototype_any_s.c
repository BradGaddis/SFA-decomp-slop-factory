#include "types.h"
extern u32 sp10;
extern u32 sp30;

M2C_UNK fn_801944B8(u32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;
extern const f32 lbl_8038AFB4;
extern const f32 lbl_8038AFB8;

u32 fn_8018AD34(u32 arg0, u32 arg1) {
    M2C_UNK *var_r4_2;
    u32 temp_r28;
    s32 temp_r25_2;
    s32 temp_r29;
    s32 temp_r31;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r25;
    u32 temp_r28_2;
    void *temp_r3_3;
    void *var_r4;

    temp_r29 = M2C_FIELD(arg1, s32 *, 0);
    if ((temp_r29 < 0) || (temp_r29 >= 0x100)) {
        return 0x80000019U;
    }
    temp_r31 = temp_r29 * 4;
    if ((u32) *((u8 *)&lbl_80301848 + temp_r31) == 0U) {
        return 0x80000000U;
    }
    /* add `extern f32 fn_8018CCF4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8018CCF4(M2C_FIELD(arg1, u32 *, 8));
    if (temp_r29 != temp_r3) {
        return 0x80000014U;
    }
    M2C_FIELD(arg1, s16 *, 0x1C) = (s16) arg0;
    var_r4 = (void *) ((int)((int)((int)((int)((int)((int)((int)(*((u8 *)&lbl_80301848 + temp_r31)))))))));
    temp_r28 = OSDisableInterrupts((u32) temp_r3);
    if ((var_r4 != NULL) && (((u16) M2C_FIELD(var_r4, u16 *, 0x1DE) != 0) || ((u16) M2C_FIELD(var_r4, u16 *, 0x1E0) != 0))) {
        temp_r25 = temp_r29 * 0x48;
        fn_801FFD40((s32) ((u8 *)&temp_r25 + lbl_802FD048), (s32) (s16) arg0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */), M2C_ERROR(/* Unable to find stack arg 0xc in block */), M2C_ERROR(/* Unable to find stack arg 0x10 in block */), M2C_ERROR(/* Unable to find stack arg 0x14 in block */));
        var_r4 = (void *) (u32) (u64) fn_80148BCC(*((u8 *)&lbl_80301848 + temp_r31), (lbl_8038AFB4 * M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r25), f32 *, 4) * (f32) M2C_ERROR(/* Read from unset register $f1 */)) / lbl_8038AFB8);
    }
    OSRestoreInterrupts(temp_r28, (u32) var_r4, M2C_ERROR(/* Read from unset register $r5 */));
    fn_801944B8(arg1);
    /* add `extern f32 fn_8018CE38(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_8018CE38((s32) M2C_FIELD(arg1, u32 *, 8), temp_r29 + 1);
    if (temp_r3_2 >= 0) {
        var_r4_2 = &lbl_80301848;
        temp_r30 = temp_r3_2 * 4;
        temp_r28_2 = OSDisableInterrupts((u32) temp_r3_2);
        temp_r3_3 = (void *) (*((u8 *)&lbl_80301848 + temp_r30));
        if ((temp_r3_3 != NULL) && (((u16) M2C_FIELD(temp_r3_3, u16 *, 0x1DE) != 0) || ((u16) M2C_FIELD(temp_r3_3, u16 *, 0x1E0) != 0))) {
            temp_r25_2 = temp_r3_2 * 0x48;
            fn_801FFD40((s32) ((u8 *)&lbl_802FD048 + temp_r25_2), (s32) (s16) arg0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */), M2C_ERROR(/* Unable to find stack arg 0xc in block */), M2C_ERROR(/* Unable to find stack arg 0x10 in block */), M2C_ERROR(/* Unable to find stack arg 0x14 in block */));
            var_r4_2 = (M2C_UNK *) (u32) (u64) fn_80148BCC(*((u8 *)&lbl_80301848 + temp_r30), (lbl_8038AFB4 * M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r25_2), f32 *, 4) * (f32) M2C_ERROR(/* Read from unset register $f1 */)) / lbl_8038AFB8);
        }
        OSRestoreInterrupts(temp_r28_2, (u32) var_r4_2, M2C_ERROR(/* Read from unset register $r5 */));
    }
    return 0U;
}
