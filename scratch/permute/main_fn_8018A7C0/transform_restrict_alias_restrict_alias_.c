#include "types.h"

typedef struct S_fn_8018A7C0_0 {
    u8 f_02B;
    u8 pad_000[0x2B];
} S_fn_8018A7C0_0;
extern s32 fn_8018C08C(s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 fn_8018D5DC(u32);
extern s32 fn_8018D670(s32);
extern u8 lbl_80305948[];

s32 fn_8018A7C0(S_fn_8018A7C0_0 * __restrict arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    S_fn_8018A7C0_0 *self = arg0;
    s32 temp_r3;

    temp_r3 = fn_8018D670((s32) (u16) self);
    if (temp_r3 < 0) {
        return temp_r3;
    }
    if (fn_8018D5DC((u32) (u16) temp_r3) <= (u16) arg1) {
        return 0x80000011;
    }
    return fn_8018C08C((s32) (u16) temp_r3, arg1, arg2, arg3, arg4, 0, (s32) (s8) M2C_FIELD(*(lbl_80305948 + (temp_r3 << 0xA) + ((arg1 * 4) & 0x3FFFC)), u8 *, 0x2B), farg0);
}
