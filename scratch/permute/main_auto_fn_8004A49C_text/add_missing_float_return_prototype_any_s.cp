#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct S_auto_fn_8004A49C_text_0 {
    u8 pad_000[0x80];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x81];
    u8 f_10D;
    u8 pad_10E[0xDE];
    f32 f_1EC;
    u16 f_1F0;
    s16 f_1F2;
    s16 f_1F4;
} S_auto_fn_8004A49C_text_0;
extern "C" f32 fn_8003C92C(f32, f32);
extern "C" void fn_800D335C(...);
extern "C" const f32 lbl_8038775C;
extern "C" const f32 lbl_80387770;
extern "C" const f32 lbl_80387774;
extern "C" const f32 lbl_80387784;
extern "C" const f32 lbl_8038778C;
extern "C" const f32 lbl_803877E0;
extern "C" f32 lbl_80385B08;
extern "C" s32 lbl_80385AFC;

extern "C" s32 fn_8004A49C(S_auto_fn_8004A49C_text_0 *arg0, f32 farg0, f32 farg1) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    M2C_UNK sp8;
    f32 temp_ret;
    s32 temp_r0;
    s16 temp_r3;
    s16 var_r0;
    s16 var_r3;
    s16 var_r4;
    s32 var_r30;

    arg0->f_1F2 = arg0->f_1F2 + ((s32) (lbl_80385AFC * 0x10) >> 8);
    temp_r3 = arg0->f_1F4;
    if (temp_r3 > 0) {
        var_r0 = arg0->f_1F2;
        if (var_r0 > temp_r3) {
            var_r0 = temp_r3;
        }
        arg0->f_1F2 = var_r0;
        var_r3 = arg0->f_1F2;
        arg0->f_1F0 = (s16) arg0->f_1F0 + ((s32) (var_r3 * lbl_80385AFC) >> 8);
    } else {
        var_r4 = arg0->f_1F2;
        temp_r0 = -temp_r3;
        if (var_r4 > temp_r0) {
            var_r4 = temp_r0;
        }
        arg0->f_1F2 = var_r4;
        var_r3 = (s16) ((s32) (arg0->f_1F2 * lbl_80385AFC) >> 8);
        arg0->f_1F0 = (s16) arg0->f_1F0 - var_r3;
    }
    if (arg0->f_10D & 1) {
        arg0->f_1EC -= lbl_80385B08;
        if (arg0->f_1EC < lbl_8038775C) {
            var_r30 = 0;
            do {
                sp10 = arg0->f_080 + fn_8003C92C( (f32)(lbl_803877E0) , (f32)(lbl_80387784) );
                sp14 = arg0->f_084 + fn_8003C92C( (f32)(lbl_803877E0) , (f32)(lbl_80387784) );
                sp18 = arg0->f_088 + fn_8003C92C( (f32)(lbl_803877E0) , (f32)(lbl_80387784) );
                fn_8003C92C( (f32)(lbl_8038778C) , (f32)(lbl_80387770) );
                fn_800D335C((s32) &sp8, 0, (s32) arg0, 0x12A, (s32) &sp10, 0, 0, 1);
                var_r30 += 1;
            } while (var_r30 < 3);
            /* add `extern f32 fn_8003C92C(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_8003C92C( (f32)(lbl_8038778C) , (f32)(lbl_80387774) );
            var_r3 = (*( s16 *)(void *)&(temp_ret));
            arg0->f_1EC = temp_ret;
        }
    }
    return (s32) var_r3;
}
