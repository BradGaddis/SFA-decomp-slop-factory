#include "types.h"

s32 *fn_8_3BCC(s32, u32, M2C_UNK *, s32 *);         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_A28;

s32 fn_8_36E0(s32 const * __restrict arg0, s32 arg1, u32 arg2) {
    s32 *self = arg0;
    u32 sp1C;
    s32 *sp18;
    s32 sp14;
    u32 sp10;
    s32 *spC;
    s32 sp8;
    s32 *temp_r3;
    void *temp_r30;

    temp_r30 = self + (arg1 * 0xC);
    sp8 = arg1;
    sp14 = arg1;
    spC = self;
    sp10 = arg2;
    sp18 = self;
    sp1C = arg2;
    temp_r3 = fn_8_3BCC(M2C_FIELD(temp_r30, s32 *, 0x5C), M2C_FIELD(temp_r30, u32 *, 0x60), &lbl_8_data_A28, &sp14);
    if (((u32) temp_r3 != (u32) M2C_FIELD(temp_r30, u32 *, 0x60)) && (fn_801FA700(*self + *temp_r3, arg2, ((s32)0), ((s32)0)) == 0)) {
        return (s32) (temp_r3 - M2C_FIELD(temp_r30, s32 *, 0x5C)) / 4;
    }
    return -1;
}
