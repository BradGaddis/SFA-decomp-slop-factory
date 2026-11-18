#include "types.h"

typedef struct S_auto_fn_801186A8_text_0 {
    u8 __attribute__((aligned(16))) pad_000[0x34];
    s32 f_034;
    u8 pad_038[0xB6];
    u8 f_0EE;
    u8 pad_0EF[0xD];
    u8 f_0FC;
    u8 _pad8[0x8];
} S_auto_fn_801186A8_text_0;
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern s32 fn_8015F430();
extern void * fn_8003D1D4();
extern void fn_80118864();
extern void fn_8015E904(...);
extern const f32 lbl_8038A5D8;
extern const f32 lbl_8038A5F8;
extern u8 *lbl_802B2900;

void fn_801186A8(S_auto_fn_801186A8_text_0 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0x20))
#define arg_sp4 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp8 (*(f32 *)(sp_frame - 0x18))
#define arg_spC (*(f32 *)(sp_frame - 0x14))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))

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
    u32 var_r7;
    u8 *temp_r3;

    temp_f31 = lbl_8038A5D8;
    var_r30 = fn_8015F430((s32) arg0, arg1) * 2;
    var_r31 = 0;
loop_15:
    if (var_r31 < arg2) {
        if (arg3 >= 0) {
            var_r3 = (fn_8015F430() >> 1) + 0x2000;
        } else {
            var_r3 = (fn_8015F430() >> 2) + 0x1000;
        }
        var_r22 = var_r3;
        if (var_r3 >= 0x10000) {
            var_r22 = var_r3 + 0xFFFF0000;
        }
        /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f28 = fn_8015EFD0(var_r22);
        temp_f29 = fn_8015F068((u32) var_r22);
        temp_f30 = fn_8015EFD0(var_r30);
        temp_f1 = fn_8015F068((u32) var_r30);
        temp_f2 = temp_f31 * temp_f1;
        arg_sp14 = temp_f29;
        arg_sp10 = (temp_f28 * temp_f30) - temp_f2;
        arg_sp18 = (temp_f28 * temp_f1) + (temp_f31 * temp_f30);
        fn_8015E904(&arg_sp10, &arg_sp10);
        var_r30 = (0x10000 / arg2) + ((var_r22 >> 1) + var_r30);
        if (var_r30 >= 0x10000) {
            var_r30 += 0xFFFF0000;
        }
        temp_r3 = fn_8003D1D4((u32) lbl_802B2900, (u32) arg0, -1, 0x140);
        if (temp_r3 != NULL) {
            M2C_FIELD(temp_r3, s32 *, 0x34) = arg3;
            if (arg3 >= 0) {
                M2C_FIELD(temp_r3, s32 *, 0x34) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x34) | 0x80);
            }
            M2C_FIELD(temp_r3, s8 *, 0xFC) = (s8) (var_r31 & 1);
            var_r7 = 0xA;
            if (arg3 == -2) {
                var_r7 = 0x18;
            }
            fn_80118864((u32) temp_r3, (u32) arg1, (u32) &arg_sp10, (u32) (s8) arg0->f_0EE, var_r7, lbl_8038A5F8);
        }
        var_r31 += 1;
        goto loop_15;
    }
}
