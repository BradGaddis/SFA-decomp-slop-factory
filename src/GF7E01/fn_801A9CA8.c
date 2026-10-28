#include "types.h"

u32 fn_801A8CE4();                                  /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
void *memcpy(void *, const void *, u32);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802195B0;
__declspec(section ".data") extern M2C_UNK lbl_802195DC;

u32 fn_801A9CA8(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK (*temp_r12)(s32, s32);
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 var_r5;
    s32 var_r5_2;
    u32 temp_r4;

    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_802195B0);
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_802195DC);
    } else {
        temp_r3 = M2C_FIELD(arg2, s32 *, 4);
        if (temp_r3 > 0) {
            temp_r4 = M2C_FIELD(arg2, u32 *, 0);
            if (temp_r4 != 0U) {
                if ((s32) arg1 == 1) {
                    temp_r7 = M2C_FIELD(arg0, s32 *, 0x1C);
                    temp_r0 = M2C_FIELD(arg0, s32 *, 0x24);
                    temp_r6 = temp_r4 - temp_r7;
                    if (temp_r6 < temp_r0) {
                        var_r5 = temp_r0 - temp_r6;
                        if (temp_r3 < var_r5) {
                            var_r5 = temp_r3;
                        }
                        memcpy((void *) (M2C_FIELD(arg0, s32 *, 0x20) + temp_r6 + temp_r7),
                               (void *) temp_r4, (u32) var_r5);
                    }
                    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x1C);
                    temp_r6_2 = M2C_FIELD(arg2, s32 *, 4);
                    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x20);
                    temp_r0_2 = temp_r6_2 + (M2C_FIELD(arg2, u32 *, 0) - temp_r3_2);
                    if (temp_r0_2 > temp_r4_2) {
                        var_r5_2 = temp_r0_2 - temp_r4_2;
                        if (temp_r6_2 < var_r5_2) {
                            var_r5_2 = temp_r6_2;
                        }
                        memcpy((void *) temp_r3_2,
                               (void *) (temp_r3_2 + (temp_r0_2 - var_r5_2)), (u32) var_r5_2);
                    }
                    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + M2C_FIELD(arg2, s32 *, 4));
                    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + M2C_FIELD(arg2, s32 *, 4));
                } else if ((s32) arg1 == 0) {
                    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + temp_r3);
                    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (M2C_FIELD(arg0, s32 *, 0x2C) + M2C_FIELD(arg2, s32 *, 4));
                } else {
                    M2C_FIELD(arg2, s32 *, 4) = 0;
                    M2C_FIELD(arg2, u32 *, 0) = 0U;
                    temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x38);
                    if (temp_r12 != NULL) {
                        temp_r12(M2C_FIELD(arg0, s32 *, 0x3C), -3);
                    }
                }
            }
        }
    }
    return fn_801A8CE4();
}
