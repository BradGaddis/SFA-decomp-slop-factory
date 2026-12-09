#include "types.h"

typedef u8 *Ptr;

extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);
extern void fn_8016F89C(Ptr);
extern f32 lbl_80389BE4;
extern f32 lbl_80389C48;

void fn_800FB140(Ptr arg0, s32 arg1, s32 arg2, s32 arg3, f32 farg0, f32 farg1, f32 farg2) {
    f32 var_f31;
    f32 f25;
    f32 f27;
    f32 f26;
    f32 f28;
    f32 temp_f0;
    s32 n;
    s32 i;

    *(u32 *) (arg0 + 0x40) |= 0x20000;
    var_f31 = lbl_80389BE4;
    temp_f0 = *(f32 *) (arg0 + 0x20);
    n = arg2;
    i = arg1;
    if (arg1 == -1) {
        f25 = *(f32 *) (arg0 + 0);
        f26 = farg0 * temp_f0;
        f27 = *(f32 *) (arg0 + 4);
        f28 = lbl_80389C48;
        *(s32 *) (arg0 + 0x28) = arg3;
        while (n > 0) {
            temp_f0 = f28 * *(f32 *) (arg0 + 0x18);
            *(f32 *) (arg0 + 0x10) = temp_f0 + farg1;
            *(f32 *) (arg0 + 0x14) = farg2;
            fn_8016F89C(arg0);
            *(f32 *) (arg0 + 0) = -(var_f31 * fn_8015EFD0(arg3) - f25);
            *(f32 *) (arg0 + 4) = var_f31 * fn_8015F068(arg3) + f27;
            n -= 1;
            var_f31 -= f26;
        }
    } else {
        f25 = farg0 * temp_f0;
        f26 = *(f32 *) (arg0 + 0);
        f27 = *(f32 *) (arg0 + 4);
        while (n > 0) {
            temp_f0 = (f32) (i % 10) * *(f32 *) (arg0 + 0x18);
            *(f32 *) (arg0 + 0x10) = farg1 + temp_f0;
            *(f32 *) (arg0 + 0x14) = farg2;
            *(s32 *) (arg0 + 0x28) = arg3;
            if ((n < arg2) && (*(f32 *) (arg0 + 0x10) == farg1)) {
                if (((i / 100) != 0) || ((i % 100) >= 10)) {
                    fn_8016F89C(arg0);
                }
            } else {
                fn_8016F89C(arg0);
            }
            var_f31 -= f25;
            i /= 10;
            *(f32 *) (arg0 + 0) = var_f31 * fn_8015EFD0(arg3) + f26;
            *(f32 *) (arg0 + 4) = var_f31 * fn_8015F068(arg3) + f27;
            n -= 1;
        }
    }
}
