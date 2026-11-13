#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_8015F1BC(f32, f32, f32);

extern "C" f32 lbl_80385AF8;
extern "C" void *lbl_80385EC0;
extern "C" const f32 lbl_80388448;
extern "C" f32 lbl_8038844C;
extern "C" const f32 lbl_80388468;
extern "C" f32 lbl_8038846C;
extern "C" const f32 lbl_80388470;

extern "C" void fn_80089D18(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f27_3;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f29;
    f32 var_f28;
    f32 temp_f3_2;
    f32 var_f30;
    f32 var_f31;
    f32 var_f3;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r31;

    if (((void *) lbl_80385EC0 != NULL) && ((s8) M2C_FIELD(lbl_80385EC0, u8 *, 0x180) != 0)) {
        if ((s16) M2C_FIELD(lbl_80385EC0, s16 *, 0x5E) != 1) {
            var_f31 = M2C_FIELD(lbl_80385EC0, f32 *, 0x38);
            var_f30 = M2C_FIELD(lbl_80385EC0, f32 *, 0x3C);
            var_f29 = M2C_FIELD(lbl_80385EC0, f32 *, 0x40);
        } else {
            temp_r3 = fn_8015F1BC(M2C_FIELD(arg1, f32 *, 0), M2C_FIELD(arg1, f32 *, 8), farg2);
            temp_f27 = fn_8015EFD0(temp_r3);
            /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f1 = fn_8015F068(temp_r3);
            temp_f0 = M2C_FIELD(lbl_80385EC0, f32 *, 0x40);
            temp_f3 = M2C_FIELD(lbl_80385EC0, f32 *, 0x38);
            var_f30 = M2C_FIELD(lbl_80385EC0, f32 *, 0x3C);
            var_f31 = (temp_f27 * temp_f3) + (temp_f1 * temp_f0);
            var_f29 = (-temp_f1 * temp_f3) + (temp_f27 * temp_f0);
        }
        temp_f2 = M2C_FIELD(arg1, f32 *, 4);
        temp_f3_2 = temp_f2 - M2C_FIELD(lbl_80385EC0, f32 *, 0x50);
        var_f28 = M2C_FIELD(lbl_80385EC0, f32 *, 0x48);
        temp_f27_2 = M2C_FIELD(lbl_80385EC0, f32 *, 0x44);
        if (temp_f3_2 > lbl_80388448) {
  var_f3 = temp_f3_2 * M2C_FIELD(lbl_80385EC0, f32 *, 0x54);
             temp_f1_2 = M2C_FIELD(lbl_80385EC0, f32 *, 0x58);
            if (var_f3 > (var_f28 * temp_f1_2)) {
                var_f3 = temp_f1_2;
            }
            var_f28 *= lbl_8038844C + var_f3;
        }
        temp_r31 = (s32) -((lbl_80388468 * lbl_80385AF8 * ((M2C_FIELD(arg1, f32 *, 8) * var_f29) + ((M2C_FIELD(arg1, f32 *, 0) * var_f31) + (temp_f2 * var_f30)))) - (f32) M2C_FIELD(lbl_80385EC0, s16 *, 0x5C));
        temp_r30 = (s32) ((lbl_8038846C * (temp_f27_2 * fn_8015F068(temp_r31 * 8))) + (f32) temp_r31);
        temp_f26 = lbl_80388470 * (temp_f27_2 * var_f28);
        temp_f27_3 = ((temp_f27_2 * fn_8015F068(temp_r30)) + lbl_8038844C) * var_f28;
        M2C_FIELD(arg0, f32 *, 0) = (f32) ((var_f31 * temp_f27_3) + (temp_f26 * fn_8015EFD0(temp_r30 * 8)));
        M2C_FIELD(arg0, f32 *, 4) = (f32) ((temp_f27_3 * var_f30) + (temp_f26 * fn_8015F068(temp_r31 * 4)));
        M2C_FIELD(arg0, f32 *, 8) = (f32) ((var_f29 * temp_f27_3) + (temp_f26 * fn_8015F068(temp_r30 * 0x10)));
        return;
    }
    M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_80388448;
    M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_80388448;
    M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_80388448;
}
