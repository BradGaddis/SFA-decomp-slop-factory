#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_801CAD3C(u32 arg0, u32 arg1) {
    u32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r29_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_ret;
    s32 var_r0;
    u32 temp_r28;
    void *temp_r29;
    void *temp_r3;
    void *temp_r30;

    temp_r30 = M2C_FIELD(arg0, void **, 0x1FFC);
    temp_r29 = M2C_FIELD(temp_r30, void **, 0);
    if ((s32) arg1 != 1) {
        if ((s32) arg1 < 1) {
            if ((s32) arg1 < 0) {

            } else {
                M2C_FIELD(temp_r30, s32 *, 0x30) = 0;
                temp_r3 = M2C_FIELD(arg0, void **, 0x1FFC);
                if ((s32) M2C_FIELD(temp_r3, s32 *, 0x2C) != 1) {
                    fn_801A2408(M2C_FIELD(temp_r3, u32 *, 0), 0U, M2C_ERROR(/* Read from unset register $f1 */));
                    fn_801DC8C0(arg0 + 0x1018, 0);
                }
            }
        } else if ((s32) arg1 < 3) {
            temp_r3_2 = fn_801A2E28(temp_r29);
            if ((temp_r3_2 == 0) || (temp_r3_2 == 1)) {
                var_r0 = 0;
            } else {
                var_r0 = 1;
            }
            if (var_r0 != 0) {
                temp_r28 = fn_801A2884((s32) temp_r29);
                fn_801D9D84((void *) arg0, &sp8, &spC);
                temp_ret = fn_801DF5FC((s32) temp_r28, sp8, spC);
                temp_r3_3 = temp_ret;
                temp_r29_2 = temp_r3_3 + M2C_FIELD(temp_r30, s32 *, 0x30);
                M2C_FIELD(temp_r30, s32 *, 0x30) = (s32) (temp_r29_2 - fn_801A2280((u32) temp_r29, M2C_BITWISE(f32, temp_ret)));
                *((s32 *) &sp14) = temp_r3_3;
                sp10 = temp_r3_3 >> 0x1F;
                sp1C = temp_r28;
                sp18 = (s32) temp_r28 >> 0x1F;
                fn_801DC838(arg0 + 0x1018, &sp10);
            }
        }
    } else {
        fn_801A2408((u32) temp_r29, 1U, M2C_ERROR(/* Read from unset register $f1 */));
        fn_801DC8C0(arg0 + 0x1018, 1);
    }
    return 0U;
}
