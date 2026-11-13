#include "types.h"

extern volatile $u32 $lbl_803863B0;

void fn_80109F3C(void) {

}

u32 fn_80109F40(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r5;
    s32 temp_r8;
    s32 temp_r9;
    void *temp_r3;

    if (((u32) lbl_803863B0 != 0U) && ((s32) arg1 >= 0)) {
        if ((s32) arg1 >= 4) {
            return arg0;
        }
        if ((s32) arg2 >= 0) {
            if ((s32) arg2 >= 4) {
                return arg0;
            }
            temp_r9 = arg1 << 7;
            temp_r8 = arg2 * 4;
            M2C_FIELD((lbl_803863B0 + temp_r9 + temp_r8), s32 *, 0x90) = 1;
            temp_r5 = arg2 * 0xC;
            M2C_FIELD((lbl_803863B0 + temp_r9 + temp_r8), s32 *, 0xF0) = (s32) M2C_ERROR(/* Read from unset register $r6 */);
            M2C_FIELD((lbl_803863B0 + temp_r9 + temp_r5), f32 *, 0xA0) = (f32) M2C_FIELD(arg0, f32 *, 0);
            M2C_FIELD((lbl_803863B0 + temp_r9 + temp_r5), f32 *, 0xA4) = (f32) M2C_FIELD(arg0, f32 *, 4);
            temp_r3 = (void *)(lbl_803863B0 + temp_r9 + temp_r5);
            M2C_FIELD(temp_r3, f32 *, 0xA8) = (f32) M2C_FIELD(arg0, f32 *, 8);
            return (u32) temp_r3;
        }
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return arg0;
    }
    return arg0;
}
