extern unsigned int fn_8007323C(...);
extern unsigned int fn_80015AE8(...);
extern unsigned int fn_80015B24(...);
extern unsigned int fn_80071874(...);
extern unsigned int fn_80071E0C(...);
extern unsigned int fn_80072A1C();
extern unsigned int fn_80072930();
extern unsigned int fn_80072A34();
extern unsigned int fn_80072A54();
extern unsigned int fn_8003D1D4(...);
extern unsigned int fn_8003CFD0(...);
extern unsigned int fn_8003CE84(...);
#include "types.h"


extern "C" {
    u8 *saved_reg_r31;
__declspec(section ".data") extern M2C_UNK lbl_8021D238;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_803853A0;
extern s8 lbl_80385E30;
extern const M2C_UNK lbl_8038808C;

u32 fn_80073084(u32 arg0, u32 arg1) {
    f32 var_f1;
    s32 var_r31;
    s32 var_r31_2;
    u32 * var_r29;
    u32 temp_r4;
    u32 var_r3;

    var_r31 = (u32) (saved_reg_r31);
    if ((u32) lbl_803853A0 != 0) {
        fn_8003CE84((u32) &lbl_802B2900, lbl_803853A0);
        fn_8003CFD0((u32) &lbl_802B2900, lbl_803853A0);
    }
    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (var_r3 != 0) {
        M2C_FIELD(&lbl_802A2B60, u32 *, 0x194) = var_r3;
        M2C_FIELD(var_r3, s16 *, 0xE) = 0x24C;
        M2C_FIELD(var_r3, M2C_UNK **, 0x1C) =  (int *) (&lbl_8038808C);
        M2C_FIELD(var_r3, s16 *, 0x38) = (s16) arg1;
        M2C_FIELD(var_r3, s16 *, 0x3A) = 0;
        M2C_FIELD(var_r3, u32 *, 0x20) = (u32) fn_80072A54;
        M2C_FIELD(var_r3, u32 *, 0x24) = (u32) fn_80072A34;
        M2C_FIELD(var_r3, u32 *, 0x2C) = (u32) fn_80072930;
        M2C_FIELD(var_r3, u32 *, 0x28) = (u32) fn_80072A1C;
        M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
        M2C_FIELD(var_r3, s8 *, 0x23C) = 1;
        M2C_FIELD(var_r3, s8 *, 0x23D) = 0;
        M2C_FIELD(var_r3, f32 *, 0x240) = (f32) M2C_FIELD(&lbl_8021D238, f32 *, 0);
        M2C_FIELD(var_r3, f32 *, 0x244) = (f32) M2C_FIELD(&lbl_8021D238, f32 *, 4);
        M2C_FIELD(var_r3, f32 *, 0x248) = (f32) M2C_FIELD(&lbl_8021D238, f32 *, 8);
        lbl_803853A0 = var_r3;
        switch (arg1) {
        case 7:
        case 25:
        case 28:
            var_r31 = 1;
            break;
        case 23:
        case 26:
            var_r31 = 2;
            break;
        }
        var_f1 = M2C_BITWISE(f32, fn_80071E0C(var_r31));
        var_r31_2 = 0;
        var_r29 = &lbl_803853A0;
        do {
            temp_r4 = *var_r29;
            if (temp_r4 != 0) {
                var_f1 = M2C_BITWISE(f32, fn_8003CE84((u32) &lbl_802B2900, temp_r4));
            }
            var_r31_2 += 1;
            var_r29 += 4;
        } while (var_r31_2 < 2);
        fn_80071874(var_f1, 0);
        fn_80015B24(2, (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_80015AE8(2, (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        lbl_80385E30 = 0;
        /* add `extern f32 fn_8007323C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8007323C(0U, 0, 0, 0, 0);
    }
    return var_r3;
}
}
