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

extern "C" u32 fn_80016388(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s16 temp_r26;
    s16 __attribute__((aligned(16))) temp_r30;
    s16 __attribute__((aligned(16))) temp_r4;
    s16 temp_r7;
    s32 temp_r29;
    u32 __attribute__((aligned(16))) phi_r8;
    s32 temp_r8_2;
    void *temp_r28;
    void *temp_r31;
    s32 temp_r8;
    u32 phi_r5;

    phi_r5 = 0U;
    if (((s16) lbl_80385BC2) && ((s16) *((u8 *)&lbl_80299748 + 0xEF0 + (arg0 * 2)) != 0)) {
        temp_r29 = arg1 * 2;
        temp_r26 = *((u8 *)&lbl_80385BB4 + temp_r29);
        if (temp_r26 > 0) {
            temp_r7 = *((u8 *)&lbl_80385BBC + temp_r29);
            temp_r30 = *((u8 *)&lbl_80299748 + 0x290 + ((arg1 << 5) + (temp_r26 * 2)));
            if (temp_r7 < 0x100) {
                temp_r31 = (u8 *)&lbl_80299748 + 0x2F0 + (((arg1 << 0xA) + (temp_r7 * 4)) - 4);
                temp_r8 = (u32) (u64) fn_80135BAC( (M2C_UNK)((u32) ((u8 *)&lbl_80299748 + 0x260)) , arg1) - lbl_80385BA8;
                temp_r4 = (s16) ((f32) temp_r8 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
                phi_r8 = (u32) temp_r8;
                if (temp_r4 > M2C_FIELD(temp_r31, s16 *, 0)) {
                    M2C_FIELD(temp_r31, s16 *, 4) = temp_r4;
                    *((u8 *)&lbl_80385BBC + temp_r29) = *((u8 *)&lbl_80385BBC + temp_r29) + 1;
                    M2C_FIELD(temp_r31, s16 *, 6) = temp_r30;
                }
            } else {
                temp_r28 = (u8 *)&lbl_80299748 + 0x2F0 + ((arg1 << 0xA) + 0x3FC);
                temp_r8_2 = (u32) (u64) fn_80135BAC( (M2C_UNK)((u32) ((u8 *)&lbl_80299748 + 0x260)) , arg1) - lbl_80385BA8;
                M2C_FIELD((u32) temp_r28, s16 *, 0) = (s16) ((f32) temp_r8_2 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
                M2C_FIELD(temp_r28, s16 *, 2) = -0x1000;
                phi_r8 = (u32) temp_r8_2;
            }
            *((u8 *)&lbl_80385BB4 + temp_r29) = temp_r26 - 1;
            phi_r5 = phi_r8;
        }
    }
    return phi_r5;
}
