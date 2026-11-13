#include "types.h"


u32 fn_8017F58C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    u16 s0;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 var_r30;
    u16 temp_r19;
    u16 temp_r20;
    u32 temp_r18;
    u32 temp_r23_2;
    u32 temp_r31;
    u32 var_r5;
    void *temp_r23;
    void *temp_r3;

    var_r30 = 0;
    temp_r3 = (void *) (fn_8017B568((s32) arg2));
    if (M2C_FIELD(M2C_FIELD(temp_r3, void **, 0), u32 (**)(), 0x24)() != 0U) {
        return 0U;
    }
    temp_r23 = M2C_FIELD(temp_r3, void **, 0x24);
    temp_r18 = fn_8017F748(arg0, arg1, (u32) temp_r3, 0U, arg3, arg4, arg5, arg6);
    if (M2C_FIELD(M2C_FIELD(temp_r23, void **, 0), u32 (**)(void *), 0x24)(temp_r23) != 0U) {
        var_r30 = M2C_FIELD(temp_r3, s32 *, 8);
        if (var_r30 != 0xC) {
            if (var_r30 < 0xC) {
                if (var_r30 < 0xA) {
                    goto block_8;
                }
            } else {
block_8:
                var_r30 = 0;
            }
        } else {
            fn_8017F748(arg0, arg1 + 1, (u32) temp_r3, 1U, arg3, arg4, arg5, arg6);
        }
    } else {
        temp_r20 = M2C_FIELD(temp_r23, u16 *, 0xC);
        temp_r22 = (arg1 << 0xD) + 0xC0000;
        temp_r19 = M2C_FIELD(temp_r23, u16 *, 0xE);
        temp_r31 = temp_r20 >> 4U;
        fn_80186E00(M2C_FIELD(temp_r23, s32 *, 0x1C), temp_r22, (s32) temp_r31);
        var_r5 = M2C_FIELD(temp_r23, u32 *, 4);
        if (var_r5 == 3U) {
            var_r5 = 0U;
        }
        fn_80186A80((s32) temp_r18, temp_r22, (s32) var_r5);
        if ((u32) M2C_FIELD(temp_r23, u32 *, 4) == 3U) {
            var_r30 = 0xD;
            temp_r23_2 = fn_8017F748(arg0, arg1 + 1, (u32) temp_r3, 0U, arg3, arg4, arg5, arg6);
            temp_r22_2 = ((arg1 + 1) << 0xD) + 0xC0000;
            fn_80186E00(M2C_FIELD(temp_r23, s32 *, 0x1C) + (((temp_r20 * temp_r19 * 2) + 0x1F) & 0xFFFFFFE0), temp_r22_2, (s32) temp_r31);
            fn_80186A80((s32) temp_r23_2, temp_r22_2, 0);
        }
    }
    return (u32) var_r30;
}
