#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802CFEE0;
__declspec(section ".data") extern M2C_UNK lbl_802CFEF0;
extern "C" u8 lbl_80385498;
extern "C" u8 lbl_80385499;
extern "C" u32 lbl_80385AE0;
extern "C" f32 lbl_80385B00;

extern "C" u32 fn_800A0984(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 s32c_385b00 = (s32) lbl_80385B00;
    s32 temp_r0;
    s32 temp_r12;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    u32 temp_r4;
    u32 temp_r9;
    u32 temp_r9_2;
    u32 temp_r9_3;
    u32 var_r8;
    void *temp_r10;
    void *temp_r11;
    void *temp_r11_2;

    temp_r6 = arg0 * 0x98;
    temp_r5 = M2C_FIELD(((u8 *)&lbl_8029A8B0 + temp_r6), s32 *, 0x10);
    var_r8 = 0;
    switch ((s32) arg1) {                           /* irregular */
    case 1:
        if ((temp_r5 & arg1) || (temp_r5 & 0x10000)) {
            M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), s32 *, 0) = 0;
            var_r8 = 1;
        }
        break;
    case 2:
        if ((temp_r5 & arg1) || (temp_r5 & 0x20000)) {
            var_r8 = 2;
            M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), s32 *, 4) = 0;
        }
        break;
    case 8:
        if ((temp_r5 & arg1) || (temp_r5 & 0x80000)) {
            var_r8 = 8;
            M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), s32 *, 8) = 0;
        }
        break;
    case 4:
        if ((temp_r5 & arg1) || (temp_r5 & 0x40000)) {
            var_r8 = 4;
            M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), s32 *, 0xC) = 0;
        }
        break;
    default:
        var_r8 = temp_r5 & arg1;
        break;
    }
    temp_r0 = arg0 * 4;
    if ((u32) lbl_80385AE0 != (u32) M2C_FIELD(((u8 *)&lbl_802CFEE0 + temp_r0), u32 *, 0)) {
        temp_r6_2 = M2C_FIELD(((u8 *)&lbl_8029A8B0 + temp_r6), s32 *, 8);
        if ((temp_r6_2 & 1) || (temp_r6_2 & 0x10000)) {
            temp_r12 = arg0 * 0x10;
            M2C_FIELD(((u8 *)&lbl_802CFEF0 + temp_r12), s32 *, 0) = (s32) (M2C_FIELD(((u8 *)&lbl_802CFEF0 + temp_r12), s32 *, 0) + s32c_385b00);
        } else {
            M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), s32 *, 0) = 0;
        }
        if ((temp_r6_2 & 2) || (temp_r6_2 & 0x20000)) {
            temp_r11 = (u8 *)&lbl_802CFEF0 + (arg0 * 0x10);
            M2C_FIELD(temp_r11, s32 *, 4) = (s32) (M2C_FIELD(temp_r11, s32 *, 4) + s32c_385b00);
        } else {
            M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), s32 *, 4) = 0;
        }
        if ((temp_r6_2 & 8) || (temp_r6_2 & 0x80000)) {
            temp_r11_2 = (u8 *)&lbl_802CFEF0 + (arg0 * 0x10);
            M2C_FIELD(temp_r11_2, s32 *, 8) = (s32) (M2C_FIELD(temp_r11_2, s32 *, 8) + s32c_385b00);
        } else {
            M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), s32 *, 8) = 0;
        }
        if ((temp_r6_2 & 4) || (temp_r6_2 & 0x40000)) {
            temp_r10 = (u8 *)&lbl_802CFEF0 + (arg0 * 0x10);
            M2C_FIELD(temp_r10, s32 *, 0xC) = (s32) (M2C_FIELD(temp_r10, s32 *, 0xC) + s32c_385b00);
        } else {
            M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), s32 *, 0xC) = 0;
        }
    }
    if ((arg1 & 1) && !(var_r8 & 1)) {
        temp_r9 = M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), u32 *, 0);
        if ((temp_r9 >= (u32) (s8) lbl_80385498) && (((temp_r9 - (s8) lbl_80385498) % (s8) lbl_80385499) == 0)) {
            var_r8 = 1;
        }
    }
    if ((arg1 & 2) && !(var_r8 & 2)) {
        temp_r9_2 = M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), u32 *, 4);
        if ((temp_r9_2 >= (u32) (s8) lbl_80385498) && (((temp_r9_2 - (s8) lbl_80385498) % (s8) lbl_80385499) == 0)) {
            var_r8 = 2;
        }
    }
    if ((arg1 & 8) && !(var_r8 & 8)) {
        temp_r9_3 = M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), u32 *, 8);
        if ((temp_r9_3 >= (u32) (s8) lbl_80385498) && (((temp_r9_3 - (s8) lbl_80385498) % (s8) lbl_80385499) == 0)) {
            var_r8 = 8;
        }
    }
    if ((arg1 & 4) && !(var_r8 & 4)) {
        temp_r4 = M2C_FIELD(((u8 *)&lbl_802CFEF0 + (arg0 * 0x10)), u32 *, 0xC);
        if ((temp_r4 >= (u32) (s8) lbl_80385498) && (((temp_r4 - (s8) lbl_80385498) % (s8) lbl_80385499) == 0)) {
            var_r8 = 4;
        }
    }
    M2C_FIELD(((u8 *)&lbl_802CFEE0 + temp_r0), s32 *, 0) = a = (s32) lbl_80385AE0;   /* once, before the first call that uses it */;
    return var_r8;
}
