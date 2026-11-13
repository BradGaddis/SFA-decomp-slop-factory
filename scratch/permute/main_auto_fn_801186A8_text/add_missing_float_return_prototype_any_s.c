#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A5D8;
extern const f32 lbl_8038A5F8;

void fn_801186A8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    s32 var_r22;
    s32 var_r30;
    s32 var_r31;
    s32 var_r3;
    u32 temp_r3;
    u32 var_r7;

    temp_f31 = lbl_8038A5D8;
    var_r30 = fn_8015F430() * 2;
    var_r31 = 0;
loop_15:
    if (var_r31 < (s32) arg2) {
        if ((s32) arg3 >= 0) {
            var_r3 = (fn_8015F430() >> 1) + 0x2000;
        } else {
            var_r3 = (fn_8015F430() >> 2) + 0x1000;
        }
        var_r22 = var_r3;
        if (var_r3 >= 0x10000) {
            var_r22 = var_r3 + 0xFFFF0000;
        }
        temp_f28 = fn_8015EFD0(var_r22);
        temp_f29 = fn_8015F068(var_r22);
  temp_f1 = fn_8015F068(var_r30);
   temp_f30 = fn_8015EFD0(var_r30);
        temp_f2 = temp_f31 * temp_f1;
        arg_sp14 = temp_f29;
        arg_sp10 = (temp_f28 * temp_f30) - temp_f2;
        arg_sp18 = (temp_f28 * temp_f1) + (temp_f31 * temp_f30);
        fn_8015E904(&arg_sp10, &arg_sp10);
        var_r30 = (0x10000 / (s32) arg2) + ((var_r22 >> 1) + var_r30);
        if (var_r30 >= 0x10000) {
            var_r30 += 0xFFFF0000;
        }
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x140);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, u32 *, 0x34) = arg3;
            if ((s32) arg3 >= 0) {
                M2C_FIELD(temp_r3, u32 *, 0x34) = (u32) (M2C_FIELD(temp_r3, u32 *, 0x34) | 0x80);
            }
            M2C_FIELD(temp_r3, s8 *, 0xFC) = (s8) (var_r31 & 1);
            var_r7 = 0xA;
            if ((s32) arg3 == -2) {
                var_r7 = 0x18;
            }
            fn_80118864(temp_r3, arg1, (u32) &arg_sp10, (u32) (s8) M2C_FIELD(arg0, u8 *, 0xEE), var_r7, lbl_8038A5F8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        }
        var_r31 += 1;
        goto loop_15;
    }
}
