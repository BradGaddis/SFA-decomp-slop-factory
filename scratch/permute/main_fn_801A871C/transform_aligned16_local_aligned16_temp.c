#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218E18;
__declspec(section ".data") extern M2C_UNK lbl_80218E44;
__declspec(section ".data") extern u8 lbl_80359B1C;

u32 fn_801A871C(u32 arg0) {
    void *var_r31;
    s32 __attribute__((aligned(16))) temp_r30;
    void *temp_r5_2;
    s32 var_r3;
    u8 *var_r4;
    void *temp_r5;
    s32 var_ctr;
    M2C_UNK sp8;
    u32 b0;

    if (arg0 == 0) {
        fn_801A8084((u32) &lbl_80218E18, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        return 0U;
    }
    fn_801A8198();
    var_r31 = NULL;
    var_r4 = &lbl_80359B1C;
  var_ctr = 0x20;
     var_r3 = 0;
loop_3:
    if ((s8) *var_r4 == 0) {
        var_r31 = (u8 *)&lbl_80359B1C + (var_r3 * 0x238);
    } else {
        var_r4 = (u8 *) var_r4 + 0x238;
        var_r3 += 1;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_3;
        }
    }
    if (var_r31 == NULL) {
        fn_801A8084((u32) &lbl_80218E44, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    } else {
        M2C_FIELD(var_r31, u32 *, 8) = arg0;
        M2C_FIELD(var_r31, s8 *, 1) = 0;
        temp_r5 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
        temp_r5_2 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
        temp_r30 = M2C_FIELD(temp_r5, s32 (**)(u32, M2C_UNK, void *), 0x24)(arg0, 1, temp_r5);
        M2C_FIELD(var_r31, s32 *, 0x18) = (s32) (M2C_FIELD(temp_r5_2, s32 (**)(u32, M2C_UNK, void *), 0x24)(arg0, 0, temp_r5_2) + temp_r30);
        M2C_FIELD(var_r31, u32 *, 0x14) = (u32) ((M2C_FIELD(var_r31, s32 *, 0x18) * 8) / 10);
        if (0 < 0x10) {
            M2C_FIELD(var_r31, s32 *, 0x50) = 0;
            M2C_FIELD(var_r31, s32 *, 0x70) = 0;
            M2C_FIELD(var_r31, s32 *, 0x90) = 0;
            M2C_FIELD(var_r31, s32 *, 0xB0) = 0;
            M2C_FIELD(var_r31, s32 *, 0xD0) = 0;
            M2C_FIELD(var_r31, s32 *, 0xF0) = 0;
            M2C_FIELD(var_r31, s32 *, 0x110) = 0;
            M2C_FIELD(var_r31, s32 *, 0x130) = 0;
            M2C_FIELD(var_r31, s32 *, 0x150) = 0;
            M2C_FIELD(var_r31, s32 *, 0x170) = 0;
            M2C_FIELD(var_r31, s32 *, 0x190) = 0;
            M2C_FIELD(var_r31, s32 *, 0x1B0) = 0;
            M2C_FIELD(var_r31, s32 *, 0x1D0) = 0;
            M2C_FIELD(var_r31, s32 *, 0x1F0) = 0;
            M2C_FIELD(var_r31, s32 *, 0x210) = 0;
            M2C_FIELD(var_r31, s32 *, 0x230) = 0;
        }
        M2C_FIELD(var_r31, s8 *, 0) = 1;
    }
    fn_801A8178();
    return (u32) var_r31;
}
