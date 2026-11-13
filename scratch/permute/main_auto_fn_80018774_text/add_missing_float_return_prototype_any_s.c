#include "types.h"

extern M2C_UNK fn_80014854();
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
extern M2C_UNK *lbl_80385190;
extern s32 lbl_80385194;
extern s32 lbl_80385C00;
extern const f32 lbl_80386D60;
extern const f32 lbl_80386D64;
extern f32 lbl_80386D90;
extern f32 lbl_80386D94;
extern const f32 lbl_80386D98;
extern const f32 lbl_80386D9C;
extern const f32 lbl_80386DA0;
extern const f32 lbl_80386DA4;
extern f32 lbl_80386DA8;

u32 fn_80018774(f32 farg0) {
    M2C_UNK *var_r31;
    f32 temp_f31;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f23;
    f32 temp_f27;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f24;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f30;
    f32 temp_f20;
    s16 var_r30;

  temp_f22 = fn_8015F068(0xE38);
   /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
   temp_f23 = fn_8015EFD0(0xE38);
    temp_f24 = lbl_80386D60;
    temp_f30 = __fres(temp_f22);
    temp_f25 = lbl_80386D64;
    var_r31 = &lbl_8029B2F0;
    temp_f26 = lbl_80386D90;
    var_r30 = 0;
    temp_f27 = lbl_80386D94;
    temp_f28 = lbl_80386D98;
    temp_f31 = __fres(temp_f23);
    temp_f29 = lbl_80386D9C;
    temp_f21 = (temp_f24 * temp_f23) / temp_f22;
    temp_f20 = __fres(temp_f21);
    do {
        M2C_FIELD(var_r31, f32 *, 0) = temp_f25;
        M2C_FIELD(var_r31, f32 *, 4) = temp_f25;
        M2C_FIELD(var_r31, f32 *, 8) = temp_f25;
        M2C_FIELD(var_r31, s16 *, 0xC) = 0;
        M2C_FIELD(var_r31, s16 *, 0xE) = 0;
        M2C_FIELD(var_r31, s16 *, 0x10) = 0;
        M2C_FIELD(var_r31, s16 *, 0x12) = 4;
        fn_80014854(var_r31 + 0x2C, 0);
        fn_80014854(var_r31 + 0x5C);
        M2C_FIELD(var_r31, s16 *, 0x14) = 0x1C71;
        M2C_FIELD(var_r31, f32 *, 0x18) = temp_f26;
        M2C_FIELD(var_r31, f32 *, 0x1C) = temp_f27;
        M2C_FIELD(var_r31, f32 *, 0x24) = temp_f24;
        M2C_FIELD(var_r31, f32 *, 0x28) = temp_f28;
        M2C_FIELD(var_r31, f32 *, 0x20) = temp_f29;
        M2C_FIELD(var_r31, f32 *, 0x8C) = temp_f21;
        M2C_FIELD(var_r31, f32 *, 0x90) = temp_f20;
        M2C_FIELD(var_r31, f32 *, 0x94) = temp_f22;
        M2C_FIELD(var_r31, f32 *, 0x98) = temp_f23;
        M2C_FIELD(var_r31, f32 *, 0x9C) = temp_f30;
        M2C_FIELD(var_r31, f32 *, 0xA0) = temp_f31;
        M2C_FIELD(var_r31, s16 *, 0xB8) = var_r30;
        M2C_FIELD(var_r31, s16 *, 0xBA) = var_r30;
        var_r30 += 1;
        var_r31 += 0xBC;
    } while (var_r30 < 8);
    lbl_80385190 = &lbl_8029B2F0;
    lbl_80385C00 = 0;
    lbl_80385194 = 1;
    return fn_801803D0(0x1C71U, lbl_80386DA0, lbl_80386DA4, lbl_80386DA8);
}
