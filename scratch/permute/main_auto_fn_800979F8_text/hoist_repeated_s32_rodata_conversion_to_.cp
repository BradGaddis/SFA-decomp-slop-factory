#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80015AB8(M2C_UNK);
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80234518;
__declspec(section ".data") extern M2C_UNK lbl_80234524;
__declspec(section ".data") extern u8 lbl_802CF7C0;
extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_80388750;
extern "C" const f32 lbl_80388754;

extern "C" void fn_800979F8(u32 arg0, u32 arg1, u32 arg2) {
    u8 *var_r26;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r30;
    s32 var_r27;
    s32 var_r28;
    u8 *temp_r3;
    u8 *var_r24;
    s32 temp_r23;
    void *temp_r4;

    var_r24 = &lbl_802CF7C0;
    var_r27 = 0;
    temp_r30 = a = (s32) lbl_80385B00;   /* once, before the first call that uses it */;
    do {
        temp_r23 = var_r27 & 1;
        var_r26 = var_r24;
        var_r28 = 0;
loop_2:
        temp_r29 = *var_r26 & 0x7F;
        if (temp_r29 > 0) {
            if ((temp_r29 > 0x40) && (fn_80015AFC(0) < 0x80)) {
                temp_r4 = (u8 *)&lbl_80234524 + (temp_r23 * 0x18) + (*((s16 *) ((u8 *)&lbl_80234518 + (temp_r23 * 6)) + (s32) (lbl_80388750 * (f32) fn_80015AB8(0))) * 4);
                temp_r3 = &(&(&lbl_802CF7C0)[((var_r27 + M2C_FIELD(temp_r4, s16 *, 2)) * 0x10) & 0x1F0])[(var_r28 + M2C_FIELD(temp_r4, s16 *, 0)) & 0xF];
                if ((temp_r3 != NULL) && ((s8) *temp_r3 == 0)) {
                    *temp_r3 = (u8) (s32) (lbl_80388754 * (f32) temp_r29);
                }
            }
            temp_r29_2 = temp_r29 - temp_r30;
            if (temp_r29_2 <= 0) {
                *var_r26 = 0;
            } else {
                *var_r26 &= 0xFFFFFF80;
                *var_r26 |= temp_r29_2;
            }
        }
        var_r28 += 1;
        var_r26 += 1;
        if (var_r28 < 0x10) {
            goto loop_2;
        }
        var_r27 += 1;
        var_r24 += 0x10;
    } while (var_r27 < 0x20);
}
