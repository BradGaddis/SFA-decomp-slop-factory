#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80135BAC(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80299748;
extern "C" s32 lbl_80385BA8;
extern "C" M2C_UNK lbl_80385BB4;
extern "C" M2C_UNK lbl_80385BBC;
extern "C" s16 lbl_80385BC2;
extern "C" f32 lbl_80385BC8;

extern "C" u32 fn_80016560(u32 arg0, u32 arg1, u32 arg2) {
    s16 temp_r25;
    s16 temp_r30;
    s16 temp_r3;
    s16 temp_r4;
    s16 temp_r6;
    s32 temp_r29;
    s32 var_r0;
    s32 var_r7;
    temp_r27 * u8;
    void *temp_r28;
    void *temp_r31;

    var_r7 = 0;
    if (((s16) lbl_80385BC2) && ((s16) *((u8 *)&lbl_80299748 + 0xEF0 + (arg0 * 2)) != 0)) {
        temp_r29 = arg1 * 2;
        temp_r25 = *((u8 *)&lbl_80385BB4 + temp_r29);
        if (temp_r25 < 0xF) {
            temp_r6 = *((u8 *)&lbl_80385BBC + temp_r29);
            temp_r27 = (u8 *)&lbl_80299748 + 0x290 + (arg1 << 5);
            temp_r30 = *(temp_r27 + (temp_r25 * 2));
            if (temp_r6 < 0x100) {
                temp_r31 = (u8 *)&lbl_80299748 + 0x2F0 + (((arg1 << 0xA) + (temp_r6 * 4)) - 4);
                var_r0 = (u32) (u64) fn_80135BAC( (M2C_UNK)((u32) ((u8 *)&lbl_80299748 + 0x260)) , arg1) - lbl_80385BA8;
                temp_r4 = (s16) ((f32) var_r0 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
                if (temp_r4 > (s16) M2C_FIELD(temp_r31, s16 *, 0)) {
                    M2C_FIELD(temp_r31, s16 *, 4) = temp_r4;
                    *((u8 *)&lbl_80385BBC + temp_r29) = *((u8 *)&lbl_80385BBC + temp_r29) + 1;
                    M2C_FIELD(temp_r31, s16 *, 6) = temp_r30;
                }
            } else {
                temp_r28 = (u8 *)&lbl_80299748 + 0x2F0 + ((arg1 << 0xA) + 0x3FC);
                var_r0 = (u32) (u64) fn_80135BAC( (M2C_UNK)((u32) ((u8 *)&lbl_80299748 + 0x260)) , arg1) - lbl_80385BA8;
                M2C_FIELD((u32) temp_r28, s16 *, 0) = (s16) ((f32) var_r0 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
                M2C_FIELD(temp_r28, s16 *, 2) = -0x1000;
            }
            temp_r3 = temp_r25 + 1;
            var_r7 = var_r0;
            *((u8 *)&lbl_80385BB4 + temp_r29) = temp_r3;
            *(temp_r27 + (temp_r3 * 2)) = (s16) arg2;
        }
    }
    return (u32) var_r7;
}
