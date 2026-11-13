#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_80057CBC();
extern "C" u32 fn_80057C54();

__declspec(section ".data") extern M2C_UNK lbl_80227BE8;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_80387A40;
extern "C" const f32 lbl_80387A50;
extern "C" const f32 lbl_80387A68;
extern "C" const f32 lbl_80387A70;
extern "C" f32 lbl_80387A80;
extern "C" const f32 lbl_80387A84;

extern "C" u32 fn_80057A88(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    void *var_r3;
    f32 temp_f6;
    s32 temp_r11;
    s32 temp_r29;
    u32 temp_r3;
    f32 *temp_r31;
    f32 temp_f1;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 0) {
        temp_r31 = (f32 *)((u8 *)&lbl_80227BE8 + 4);
        M2C_FIELD(arg0, f32 *, 0x40) = -((lbl_80387A80 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x40));
        temp_f1 = temp_r31[M2C_FIELD(arg0, s32 *, 0x94) * 3];
        if (M2C_FIELD(arg0, f32 *, 0x40) < temp_f1) {
            M2C_FIELD(arg0, f32 *, 0x40) = temp_f1;
            temp_r29 = M2C_FIELD(arg0, s32 *, 0x94);
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
            if (temp_r3 != 0) {
                f32 lim = (f32) (s32) M2C_FIELD(&lbl_80227BE8, f32 *, 4);
                temp_r11 = temp_r29 * 0xC;
                M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *))(fn_80057C54);
                M2C_FIELD(temp_r3, void (**)(s32), 0x2C) = (void (*)(int))(fn_80057CBC);
                M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
                temp_f6 = *(f32 *)((u8 *)temp_r31 + temp_r11);
                M2C_FIELD(temp_r3, s32 *, 0x84) = 0x100008A7;
                M2C_FIELD(temp_r3, f32 *, 0x40) = temp_f6;
                M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) lbl_80387A70;
                M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) lbl_80387A84;
                M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) (temp_f6 - lim);
                M2C_FIELD(temp_r3, f32 *, 0x54) = (f32) lbl_80387A40;
                M2C_FIELD(temp_r3, f32 *, 0x58) = (f32) (M2C_FIELD(((u8 *)&lbl_80227BE8 + temp_r11), f32 *, 0x10) - temp_f6);
                M2C_FIELD(temp_r3, f32 *, 0x5C) = (f32) lbl_80387A68;
                M2C_FIELD(temp_r3, f32 *, 0x60) = (f32) lbl_80387A50;
                M2C_FIELD(temp_r3, f32 *, 0x64) = (f32) lbl_80387A50;
                M2C_FIELD(temp_r3, s32 *, 0x68) = 0;
                M2C_FIELD(temp_r3, s32 *, 0x6C) = 0;
                M2C_FIELD(temp_r3, f32 *, 0x70) = (f32) lbl_80387A50;
                M2C_FIELD(temp_r3, f32 *, 0x74) = (f32) lbl_80387A50;
                M2C_FIELD(temp_r3, f32 *, 0x78) = (f32) lbl_80387A50;
                M2C_FIELD(temp_r3, f32 *, 0x7C) = (f32) lbl_80387A40;
                M2C_FIELD(temp_r3, s32 *, 0x80) = 0x01000004;
            }
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
    }
    var_r3 = M2C_FIELD(arg0, void **, 0x10);
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) M2C_FIELD(var_r3, f32 *, 0x9C);
    if (M2C_FIELD(arg0, f32 *, 0x7C) <= lbl_80387A40) {
        fn_8003CE84((u32) &lbl_802B2900, arg0);
        var_r3 = (void *)(fn_8003CFD0((u32) &lbl_802B2900, arg0));
    }
    return (u32) var_r3;
}
