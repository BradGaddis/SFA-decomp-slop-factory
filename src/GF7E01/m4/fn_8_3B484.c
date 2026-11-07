#include "types.h"

void fn_801F7510(u32, u32, ...);
M2C_UNK fn_8_4AA88(void *, u32, M2C_UNK);           /* extern */
M2C_UNK fn_8_4B2A8(void *, M2C_UNK, u32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK memcpy(s32, s32, u32);                      /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_ADC;

void *fn_8_3B484(void *arg0, void *arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u32 spC;
    u32 sp8;
    u32 *var_r3;
    u32 temp_r31;
    u32 temp_r4;

    sp8 = arg3;
    if (arg2 > (u32) M2C_FIELD(arg1, u32 *, 0)) {
        fn_801F7510((u32) ((u8 *) &__files + 0xA0), (u32) &lbl_8_rodata_ADC);
        abort();
    }
    var_r3 = &sp8;
    temp_r4 = M2C_FIELD(arg1, u32 *, 0) - arg2;
    spC = temp_r4;
    if (temp_r4 < sp8) {
        var_r3 = &spC;
    }
    temp_r31 = *var_r3;
    if (arg0 == arg1) {
        fn_8_4B2A8(arg0, 0, arg2, 0, 0);
        fn_8_4AA88(arg0, temp_r31, 1);
    } else {
        fn_8_4AA88(arg0, temp_r31, 0);
        memcpy(M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg1, s32 *, 8) + arg2, temp_r31);
    }
    return arg0;
}
