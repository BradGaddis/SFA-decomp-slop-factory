#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

extern "C" u32 fn_80032A8C(u32 arg0, u32 arg1) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    M2C_UNK (*temp_r12)(u32, f32 *, s16 *, M2C_UNK);
    s32 var_r0;
    s32 var_r3;
    u32 temp_r4_2;
    u8 temp_r0;
    u8 temp_r4;

    if ((u8) M2C_FIELD(arg1, u8 *, 0xF9) != 0) {
        return -1U;
    }
    if ((arg0 == 0) || (arg1 == 0)) {
        var_r3 = -1;
    } else if ((u32) (M2C_FIELD(arg1, s32 *, 0) + 0x10000) == -1U) {
        var_r3 = -1;
    } else if ((u32) (M2C_FIELD(arg0, s32 *, 0) + 0x10000) == -1U) {
        var_r3 = -1;
    } else if (((u32) M2C_FIELD(arg1, u32 *, 0xF0) != 0) && ((u8) M2C_FIELD(arg1, u8 *, 0xE6) < 4U)) {
        var_r3 = -2;
    } else {
        M2C_FIELD(arg0, u32 *, 0xF0) = arg1;
        M2C_FIELD(arg1, u32 *, 0xF0) = arg0;
        temp_r4 = M2C_FIELD(arg0, u8 *, 0xE6);
        M2C_FIELD(arg1, u16 *, 0xC8) = (u16) (M2C_FIELD(arg1, u16 *, 0xC8) & 0xFFFF3FF0);
        if (!(temp_r4 < 4U)) {
                return 0U;
            }
                M2C_FIELD(arg1, u16 *, 0xC8) = (u16) (M2C_FIELD(arg1, u16 *, 0xC8) | ((1 << temp_r4) | 0xC000));
                M2C_FIELD(arg1, u8 *, 0xE6) = temp_r4;
                } else {
                M2C_FIELD(arg1, u8 *, 0xE6) = 6U;
                }
                var_r3 = 0;
                M2C_FIELD(arg1, u8 *, 0xE7) = (u8) M2C_FIELD(arg0, u8 *, 0xE7);
                M2C_FIELD(arg1, u8 *, 0xE8) = (u8) M2C_FIELD(arg0, u8 *, 0xE8);
                M2C_FIELD(arg1, u8 *, 0xE9) = (u8) M2C_FIELD(arg0, u8 *, 0xE9);
                M2C_FIELD(arg1, s16 *, 0xDE) = (s16) M2C_FIELD(arg0, s16 *, 0xDE);
                M2C_FIELD(arg1, s16 *, 0xE0) = (s16) M2C_FIELD(arg0, s16 *, 0xE0);
                }
                if (var_r3 == 0) {
                temp_r12 = M2C_FIELD(arg1, M2C_UNK (**)(u32, f32 *, s16 *, M2C_UNK), 0xF4);
                if (temp_r12 != NULL) {
                sp10 = M2C_FIELD(arg1, f32 *, 0x80);
                sp14 = M2C_FIELD(arg1, f32 *, 0x84);
                sp18 = M2C_FIELD(arg1, f32 *, 0x88);
                sp8 = (s16) M2C_FIELD(arg1, s32 *, 0x90);
                spA = (s16) M2C_FIELD(arg1, s32 *, 0x94);
                spC = (s16) M2C_FIELD(arg1, s32 *, 0x98);
                temp_r12(arg1, &sp10, &sp8, 0);
                temp_r0 = M2C_FIELD(arg1, u8 *, 4);
                switch ((s32) temp_r0) {                /* irregular */
                case 6:
                M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48)), s8 *, 0x13) = 1;
                break;
                case 7:
                M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48)), s8 *, 0x13) = 2;
                break;
                default:
                M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48)), s8 *, 0x13) = 0;
                break;
        }
        if ((arg0 != 0) && (arg1 != 0)) {
            temp_r4_2 = M2C_FIELD(arg0, u32 *, 0xF0);
            if (temp_r4_2 == 0) {
                var_r0 = -1;
            } else if ((u32) (M2C_FIELD(temp_r4_2, s32 *, 0) + 0x10000) == -1U) {
                var_r0 = -1;
            } else if ((u32) M2C_FIELD(temp_r4_2, u32 *, 0xF0) != arg0) {
                var_r0 = -2;
            } else {
                var_r0 = 0;
            }
            if (var_r0 == 0) {
                M2C_FIELD(arg0, u32 *, 0xF0) = 0U;
                M2C_FIELD(arg1, u32 *, 0xF0) = 0U;
                M2C_FIELD(arg0, u8 *, 0xE7) = (u8) M2C_FIELD(arg1, u8 *, 0xE7);
                M2C_FIELD(arg0, u8 *, 0xE8) = (u8) M2C_FIELD(arg1, u8 *, 0xE8);
                M2C_FIELD(arg1, u8 *, 0xE7) = 0U;
                M2C_FIELD(arg0, s16 *, 0xDE) = (s16) M2C_FIELD(arg1, s16 *, 0xDE);
                M2C_FIELD(arg1, u16 *, 0xC8) = (u16) (M2C_FIELD(arg1, u16 *, 0xC8) & 0xFFFF3FF0);
                M2C_FIELD(arg1, u8 *, 0xE6) = 6U;
            }
        }
        return -1U;
    }
    return -1U;
}
