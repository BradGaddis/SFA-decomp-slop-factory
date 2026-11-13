#include "types.h"

typedef struct S_fn_801E42C0_0 {
    u8 * f_000;
    u8 pad_004[0x1B4];
    s32 f_1B8;
    u8 pad_1BC[0x4];
    s32 f_1C0;
    s32 f_1C4;
    s32 f_1C8;
    s32 f_1CC;
} S_fn_801E42C0_0;
typedef struct S_fn_801E42C0_2 {
    u8 pad_000[0x3C];
    s32 f_03C;
} S_fn_801E42C0_2;
extern s32 fn_801A5F60(s32, s32, s32, s32, s32, s32);
extern s32 fn_801E4EE8(u32);
extern s32 fn_801E5250(u32);
extern void fn_801E0538(u32, ...);
extern u8 lbl_8021BA28[];
extern u8 lbl_8021BA60[];

void fn_801E42C0(S_fn_801E42C0_0 * __restrict arg0, s32 arg1, S_fn_801E42C0_2 * __restrict arg2) {
    S_fn_801E42C0_0 *self = arg0;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_ret;
    s32 temp_ret_2;
    u8 *temp_r5;

    temp_ret = fn_801E5250((u32) self);
    if (temp_ret == 0) {
        fn_801E0538((u32) lbl_8021BA60);
        return;
    }
    temp_r5 = self->f_000;
    M2C_FIELD(temp_r5, M2C_UNK (**)(S_fn_801E42C0_0 *, s32, u8 *), 0x3C)(self, fn_801E4EE8((u32) self), temp_r5);
    temp_ret_2 = fn_801A5F60(arg1, (s32) arg2, self->f_1B8, (s32) &sp10, (s32) &sp8, (s32) &spC);
    if (temp_ret_2 == 0) {
        self->f_1C4 = sp10;
        self->f_1C8 = sp8;
        self->f_1CC = spC;
        self->f_1C0 = 1;
        return;
    }
    fn_801E0538((u32) lbl_8021BA28);
}
