#include "types.h"

u32 fn_801F2518(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 temp_cr0_eq;
    s32 temp_r10;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r7;
    s32 temp_r9_2;
    s32 temp_r8;
    u32 *temp_r5;
    u32 *temp_r5_2;
    u32 *var_r6;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r9;
    u32 var_r7;
    u32 var_r0;

    temp_r5 = (unsigned int *) (*((u8 *) (arg0) + ((M2C_FIELD(arg0, s32 *, 0xC) & 0xFFFFFFF8) - 4)));
    if (temp_r5 == NULL) {
        M2C_FIELD(arg0, u32 *, 8) = 0U;
        return 0U;
    }
    var_r6 = temp_r5;
    var_r0 = *temp_r5 & 0xFFFFFFF8;
    var_r7 = var_r0;
    while (1) {
        if (var_r0 < arg1) {
            var_r6 = M2C_FIELD(var_r6, u32 **, 0xC);
            var_r0 = M2C_FIELD(var_r6, u32 *, 0) & 0xFFFFFFF8;
            if (var_r7 < var_r0) {
                var_r7 = var_r0;
            }
            if (var_r6 == temp_r5) {
                M2C_FIELD(arg0, u32 *, 8) = var_r7;
                return 0U;
            }
            continue;
        }
        {
            if ((u32) (var_r0 - arg1) >= 0x50U) {
                temp_r9 = M2C_FIELD(var_r6, u32 *, 0);
                temp_r5_2 = var_r6 + arg1;
                temp_r10 = (M2C_FIELD(var_r6, s32 *, 4) & 0xFFFFFFFE) | 1;
                temp_cr0_eq = (temp_r9 & 4) == 0;
                M2C_FIELD(var_r6, s32 *, 4) = temp_r10;
                temp_r9_2 = temp_r9 & 0xFFFFFFF8;
                temp_r8 = (temp_r9 & 2) == 0;
                M2C_FIELD(var_r6, u32 *, 0) = arg1;
                temp_r7 = temp_r8 == 0;
                if (temp_cr0_eq == 0) {
                    M2C_FIELD(var_r6, u32 *, 0) |= 4;
                }
                if (temp_r7 != 0) {
                    M2C_FIELD(var_r6, u32 *, 0) |= 2;
                    M2C_FIELD(temp_r5_2, u32 *, 0) |= 4;
                } else {
                    M2C_FIELD(temp_r5_2, u32 *, -4) = arg1;
                }
                M2C_FIELD(temp_r5_2, s32 *, 4) = temp_r10;
                temp_r4 = temp_r9_2 - arg1;
                M2C_FIELD(temp_r5_2, u32 *, 0) = temp_r4;
                if (temp_r7 != 0) {
                    M2C_FIELD(temp_r5_2, u32 *, 0) |= 4;
                }
                if (temp_r7 != 0) {
                    M2C_FIELD(temp_r5_2, u32 *, 0) |= 2;
                    *(temp_r5_2 + temp_r4) = *(temp_r5_2 + temp_r4) | 4;
                } else {
                    *(temp_r5_2 + (temp_r4 - 4)) = temp_r4;
                }
                if (temp_r8 != 0) {
                    M2C_FIELD(temp_r5_2, u32 **, 0xC) = (u32 *) M2C_FIELD(var_r6, u32 **, 0xC);
                    M2C_FIELD(M2C_FIELD(temp_r5_2, u32 **, 0xC), u32 **, 8) = temp_r5_2;
                    M2C_FIELD(temp_r5_2, u32 **, 8) = var_r6;
                    M2C_FIELD(var_r6, u32 **, 0xC) = temp_r5_2;
                }
            }
            *((u8 *) (arg0) + ((M2C_FIELD(arg0, s32 *, 0xC) & 0xFFFFFFF8) - 4)) = (unsigned char) (M2C_FIELD(var_r6, u32 **, 0xC));
            temp_r4_2 = M2C_FIELD(var_r6, u32 *, 0);
            temp_r4_3 = temp_r4_2 & 0xFFFFFFF8;
            M2C_FIELD(var_r6, u32 *, 0) = temp_r4_2 | 2;
            *(var_r6 + temp_r4_3) = *(var_r6 + temp_r4_3) | 4;
            temp_r4_4 = (M2C_FIELD(arg0, s32 *, 0xC) & 0xFFFFFFF8) - 4;
            if ((u32) *((u8 *) (arg0) + temp_r4_4) == (u32) var_r6) {
                *((u8 *) (arg0) + temp_r4_4) = (unsigned char) (M2C_FIELD(var_r6, u32 **, 0xC));
            }
            if ((u32) *((u8 *) (arg0) + temp_r4_4) == (u32) var_r6) {
                *((u8 *) (arg0) + temp_r4_4) = 0;
                M2C_FIELD(arg0, u32 *, 8) = 0U;
            } else {
                M2C_FIELD(M2C_FIELD(var_r6, u32 **, 0xC), void **, 8) = (void *) M2C_FIELD(var_r6, void **, 8);
                M2C_FIELD(M2C_FIELD(var_r6, void **, 8), u32 **, 0xC) = (u32 *) M2C_FIELD(var_r6, u32 **, 0xC);
            }
            return (u32) var_r6;
        }
    }
}