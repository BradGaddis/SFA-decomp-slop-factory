#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386408;
extern u32 lbl_8038640C;
extern const f32 lbl_8038A418;
extern const f32 lbl_8038A41C;
extern const f32 lbl_8038A420;

void fn_80112690();
void fn_80112644();
void fn_80112634();
void fn_80112284(u32 arg0);
u32 fn_8003D1D4(void *arg0, u32 arg1, s32 arg2, s32 arg3);
u32 fn_800FADE0(void *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

u32 fn_80112178(u32 arg0) {
    u32 var_r3;

    var_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x1F0);
    if (var_r3 != 0) {
        M2C_FIELD(var_r3, u32 *, 0x20) = (u32) fn_80112690;
        M2C_FIELD(var_r3, u32 *, 0x2C) = (u32) fn_80112644;
        M2C_FIELD(var_r3, u32 *, 0x28) = (u32) fn_80112634;
        M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
        M2C_FIELD(var_r3, f32 *, 0x1DC) = lbl_8038A418;
        M2C_FIELD(var_r3, u32 *, 0x1E0) = 0;
        fn_800FADE0((void *) (var_r3 + 0x90), 4, 0x100039E1, lbl_8038A418, lbl_8038A418,
                    lbl_8038A41C, lbl_8038A420, lbl_8038A420);
        fn_800FADE0((void *) (var_r3 + 0xE0), 4, 0x100039E1, lbl_8038A418, lbl_8038A418,
                    lbl_8038A41C, lbl_8038A420, lbl_8038A420);
        fn_800FADE0((void *) (var_r3 + 0x130), 4, 0x100039E1, lbl_8038A418, lbl_8038A418,
                    lbl_8038A41C, lbl_8038A420, lbl_8038A420);
        fn_80112284(var_r3);
        lbl_80386408 = var_r3;
        lbl_8038640C = var_r3;
    }
    return var_r3;
}
