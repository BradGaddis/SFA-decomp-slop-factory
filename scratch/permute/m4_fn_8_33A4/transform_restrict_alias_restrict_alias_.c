#include "types.h"

typedef struct S_fn_8_33A4_0 {
    u8 * f_000;
    u8 f_004;
    u8 pad_005[0x3];
    s32 f_008;
    s32 f_00C;
    s32 f_010;
    s32 f_014;
    s32 f_018;
    u8 pad_01C[0x78];
    s32 f_094;
    u8 pad_098[0x38];
    u8 * f_0D0;
    u8 pad_0D4[0x10];
    u8 * f_0E4;
} S_fn_8_33A4_0;
typedef struct S_fn_8_33A4_3 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
    s32 f_00C;
    u8 pad_010[0x18];
    s32 f_028;
} S_fn_8_33A4_3;
typedef struct S_fn_8_33A4_4 {
    s32 f_000;
} S_fn_8_33A4_4;
extern s32 fn_8_5039C(s32, s32, s32);
extern void __ptmf_scall(s32, s32);
extern u8 lbl_8_data_9F4[];
extern u8 lbl_8_data_A18[];

void fn_8_33A4(S_fn_8_33A4_0 * __restrict arg0, s32 arg1, s32 arg2, S_fn_8_33A4_3 *__restrict arg3, S_fn_8_33A4_4 *__restrict arg4, s32 arg5, s32 arg6) {
    S_fn_8_33A4_0 *self = arg0;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9;
    u8 *temp_r3;
    u8 *var_r26;
    void *temp_r3_2;

    var_r26 = self->f_0E4;
    if (arg1 == (s32) M2C_FIELD(var_r26, s32 *, 0x94)) {

    } else {
        var_r26 = (unsigned char *) (fn_8_5039C((s32) var_r26, arg1, 1));
    }
    if (var_r26 != NULL) {
        __ptmf_scall((s32) var_r26, (s32) arg4);
    }
    if ((var_r26 == NULL) || ((u8) arg2 != 0)) {
        temp_r3 = self->f_0D0;
        temp_r3_2 = M2C_FIELD(*temp_r3, void *(**)(u8 *, M2C_UNK), 0xC)(temp_r3, 0x1C);
        if (temp_r3_2 != NULL) {
            temp_r9 = arg3->f_000;
            temp_r8 = arg3->f_004;
            temp_r7 = arg3->f_008;
            M2C_FIELD(temp_r3_2, u8 **, 8) = lbl_8_data_9F4;
            M2C_FIELD(temp_r3_2, s32 *, 0) = arg1;
            M2C_FIELD(temp_r3_2, s8 *, 4) = (s8) arg2;
            M2C_FIELD(temp_r3_2, u8 **, 8) = lbl_8_data_A18;
            M2C_FIELD(temp_r3_2, s32 *, 0xC) = (s32) arg4->f_000;
            M2C_FIELD(temp_r3_2, s32 *, 0x10) = temp_r9;
            M2C_FIELD(temp_r3_2, s32 *, 0x14) = temp_r8;
            sp8 = temp_r9;
            spC = temp_r8;
            sp10 = temp_r7;
            M2C_FIELD(temp_r3_2, s32 *, 0x18) = temp_r7;
        }
        M2C_FIELD(*temp_r3, M2C_UNK (**)(u8 *, void *), 0x28)(temp_r3, temp_r3_2);
    }
}
