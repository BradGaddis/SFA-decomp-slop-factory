#include "types.h"

__declspec(section ".data") extern u32 lbl_8021CA18;

u32 fn_801F1BF4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u16 s0;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r6;
    M2C_UNK *temp_r6_2;
    s32 temp_r0;
    u32 *var_r6;
    u32 var_r3;
    u32 var_r7;
    void *__restrict temp_r5;
    void *__restrict temp_r8;

    *((s32 *) &var_r3) = arg0;
    var_r7 = 0;
    var_r6 = &lbl_8021CA18;
loop_2:
    if (arg2 > (u32) *var_r6) {
        var_r6 += 4;
        var_r7 += 1;
        goto loop_2;
    }
    temp_r8 = (void *)(arg1 - 4);
    temp_r4 = M2C_FIELD(arg1, M2C_UNK **, -4);
    temp_r5 = (void *)(var_r3 + ((var_r7 * 8) + 4));
    if ((void *) M2C_FIELD(temp_r4, void **, 0xC) == NULL) {
        temp_r6 = M2C_FIELD(temp_r5, M2C_UNK **, 4);
        if (temp_r6 != temp_r4) {
            if ((M2C_UNK *) M2C_FIELD(temp_r5, M2C_UNK **, 0) == temp_r4) {
                M2C_FIELD(temp_r5, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6;
                M2C_FIELD(temp_r5, M2C_UNK **, 0) = (M2C_UNK *) *M2C_FIELD(temp_r5, M2C_UNK **, 0);
            } else {
                M2C_FIELD(M2C_FIELD(temp_r4, M2C_UNK **, 0), M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r4, M2C_UNK **, 4);
                *M2C_FIELD(temp_r4, M2C_UNK **, 4) = (int)(M2C_FIELD(temp_r4, M2C_UNK **, 0));
                M2C_FIELD(temp_r4, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r5, M2C_UNK **, 4);
                M2C_FIELD(temp_r4, M2C_UNK **, 0) = (int *)(*M2C_FIELD(temp_r4, M2C_UNK **, 4));
                M2C_FIELD(M2C_FIELD(temp_r4, M2C_UNK **, 0), M2C_UNK **, 4) = temp_r4;
                *M2C_FIELD(temp_r4, M2C_UNK **, 4) = (int)(temp_r4);
                M2C_FIELD(temp_r5, M2C_UNK **, 4) = temp_r4;
            }
        }
    }
    M2C_FIELD(temp_r8, void **, 4) = (void *) M2C_FIELD(temp_r4, void **, 0xC);
    M2C_FIELD(temp_r4, void **, 0xC) = temp_r8;
    temp_r0 = M2C_FIELD(temp_r4, s32 *, 0x10) - 1;
    M2C_FIELD(temp_r4, s32 *, 0x10) = temp_r0;
    if (temp_r0 == 0) {
        if ((M2C_UNK *) M2C_FIELD(temp_r5, M2C_UNK **, 4) == temp_r4) {
            M2C_FIELD(temp_r5, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r4, M2C_UNK **, 4);
        }
        if ((M2C_UNK *) M2C_FIELD(temp_r5, M2C_UNK **, 0) == temp_r4) {
            M2C_FIELD(temp_r5, M2C_UNK **, 0) = (M2C_UNK *) M2C_FIELD(temp_r4, M2C_UNK **, 0);
        }
        M2C_FIELD(M2C_FIELD(temp_r4, M2C_UNK **, 0), M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r4, M2C_UNK **, 4);
        temp_r6_2 = M2C_FIELD(temp_r4, M2C_UNK **, 4);
        *temp_r6_2 = (int)(M2C_FIELD(temp_r4, M2C_UNK **, 0));
        if ((M2C_UNK *) M2C_FIELD(temp_r5, M2C_UNK **, 4) == temp_r4) {
            M2C_FIELD(temp_r5, M2C_UNK **, 4) = NULL;
        }
        if ((M2C_UNK *) M2C_FIELD(temp_r5, M2C_UNK **, 0) == temp_r4) {
            M2C_FIELD(temp_r5, M2C_UNK **, 0) = NULL;
        }
        var_r3 = fn_801F201C(var_r3, (u32) temp_r4, (u32) temp_r5, (u32) temp_r6_2, var_r7, (u32) temp_r8, M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    }
    return var_r3;
}
