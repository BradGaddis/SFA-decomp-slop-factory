#include "types.h"

typedef struct S_fn_8_2954_0 {
    u8 * f_000;
    u8 f_004;
    u8 pad_005[0x3];
    s32 f_008;
    s32 f_00C;
    s32 f_010;
    s32 f_014;
    u8 pad_018[0x7C];
    s32 f_094;
    u8 pad_098[0x38];
    u8 * f_0D0;
    u8 pad_0D4[0x10];
    u8 * f_0E4;
} S_fn_8_2954_0;
typedef struct S_fn_8_2954_4 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_fn_8_2954_4;
extern s32 fn_8_5039C(s32, s32, s32, s32, s32);
extern void __ptmf_scall(s32);
extern u8 lbl_8_data_9B0[];
extern u8 lbl_8_data_9E4[];
extern u8 lbl_8_data_9F4[];

s32 fn_8_2954(S_fn_8_2954_0 *arg0, s32 arg1, s32 arg2, s32 arg3, S_fn_8_2954_4 arg4[0], s32 arg5, s32 arg6) {
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 var_r31;
    u8 *temp_r3;
    u8 *var_r28;
    void *temp_r3_2;

    var_r31 = 0;
    sp14 = M2C_FIELD(lbl_8_data_9B0, s32 *, 0);
    sp18 = M2C_FIELD(lbl_8_data_9B0, s32 *, 4);
    sp1C = M2C_FIELD(lbl_8_data_9B0, s32 *, 8);
    var_r28 = arg0->f_0E4;
    if (arg1 == (s32) M2C_FIELD(var_r28, s32 *, 0x94)) {

    } else {
        var_r28 = (unsigned char *) (fn_8_5039C((s32) var_r28, arg1, 1, M2C_FIELD(lbl_8_data_9B0, s32 *, 0), (s32) lbl_8_data_9B0));
    }
    if (var_r28 != NULL) {
        __ptmf_scall((s32) var_r28);
        var_r31 = 1;
    }
    if ((var_r28 == NULL) || ((arg2 & 0xFF) != 0)) {
        temp_r3 = arg0->f_0D0;
        temp_r3_2 = M2C_FIELD(*temp_r3, void *(**)(u8 *, M2C_UNK), 0xC)(temp_r3, 0x18);
        if (temp_r3_2 != NULL) {
            sp8 = sp14;
            M2C_FIELD(temp_r3_2, u8 **, 8) = lbl_8_data_9F4;
            M2C_FIELD(temp_r3_2, s32 *, 0) = arg1;
            M2C_FIELD(temp_r3_2, s8 *, 4) = (s8) arg2;
            M2C_FIELD(temp_r3_2, u8 **, 8) = lbl_8_data_9E4;
            M2C_FIELD(temp_r3_2, s32 *, 0xC) = sp14;
            M2C_FIELD(temp_r3_2, s32 *, 0x10) = sp18;
            spC = sp18;
            sp10 = sp1C;
            M2C_FIELD(temp_r3_2, s32 *, 0x14) = sp1C;
        }
        M2C_FIELD(*temp_r3, M2C_UNK (**)(u8 *, void *), 0x28)(temp_r3, temp_r3_2);
    }
    return var_r31;
}
