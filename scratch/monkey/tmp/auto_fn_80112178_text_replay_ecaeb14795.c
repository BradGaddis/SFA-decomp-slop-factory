#include "types.h"
extern u32 fn_80112634();
extern u32 fn_80112644();
extern u32 fn_80112690();
extern u32 saved_reg_lr;

u32 fn_80112284(u32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386408;
extern u32 lbl_8038640C;
extern const f32 lbl_8038A418;
extern const f32 lbl_8038A41C;
extern f32 lbl_8038A420;

u32 fn_80112178(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u32 temp_r31;
    u32 var_r3;

    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x1F0U);
    temp_r31 = var_r3;
    if (temp_r31 != 0) {
        M2C_FIELD(temp_r31, u32 (**)(u32), 0x20) = fn_80112690;
        M2C_FIELD(temp_r31, void (**)(void *), 0x2C) = (void (*)(void *))((unsigned int)((void (*)(void *))((unsigned int)((void (*)(void *))(fn_80112644)))));
        M2C_FIELD(temp_r31, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_80112634))))))))))))))))))))))))))))));
        M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 1);
        M2C_FIELD(temp_r31, f32 *, 0x1DC) = (f32) lbl_8038A418;
        M2C_FIELD(temp_r31, s32 *, 0x1E0) = 0;
        fn_800FADE0(lbl_8038A418, lbl_8038A418, lbl_8038A41C, lbl_8038A420, lbl_8038A420);
        fn_800FADE0(lbl_8038A418, lbl_8038A418, lbl_8038A41C, lbl_8038A420, lbl_8038A420);
        fn_800FADE0(lbl_8038A418, lbl_8038A418, lbl_8038A41C, lbl_8038A420, lbl_8038A420);
        var_r3 = fn_80112284(temp_r31);
        lbl_80386408 = temp_r31;
        lbl_8038640C = temp_r31;
    }
    return var_r3;
}
