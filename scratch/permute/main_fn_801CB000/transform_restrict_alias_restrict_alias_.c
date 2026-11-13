#include "types.h"

typedef struct S_fn_801CB000_0 {
    u8 * f_1FFC;
    u8 pad_000[0x48];
    s32 f_048;
    u8 pad_04C[0x1FB0];
} S_fn_801CB000_0;
typedef struct S_fn_801CB000_1 {
    s32 f_000;
} S_fn_801CB000_1;
typedef struct S_fn_801CB000_2 {
    s32 f_000;
} S_fn_801CB000_2;
extern s32 fn_801A2934(s32, s32, s32, s32);
extern s32 fn_801A2E28(void *);
extern s32 fn_801DA44C(void *, s32 *, s32 *);
extern s32 fn_801DBDE8(s32, s32, s32, s32);
extern s32 fn_801DF7B4(void);
extern s32 fn_801DF824(void);
extern u8 lbl_8036C1A8[];

s32 fn_801CB000(S_fn_801CB000_0 * __restrict arg0, S_fn_801CB000_1 * __restrict arg1, S_fn_801CB000_2 * __restrict arg2) {
    S_fn_801CB000_0 *self = arg0;
    u8 *temp_r31;
    void *temp_r30;
    u32 sp34;
    u32 sp3C;
    M2C_UNK sp30;
    u32 sp2C;
    s32 sp28;
    u32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_ret;
    s32 temp_ret_2;

    temp_r31 = self->f_1FFC;
    temp_r30 = M2C_FIELD(temp_r31, void **, 0);
    if (fn_801DA44C(self, &arg1->f_000, &arg2->f_000) == 0) {
        return 0;
    }
    if ((s32) self->f_048 == 4) {
        *lbl_8036C1A8 = fn_801A2E28(temp_r30);
        fn_801A2934((s32) temp_r30, (s32) &sp8, (s32) &spC, (s32) lbl_8036C1A8);
        sp14 = sp8;
        sp10 = sp8 >> 0x1F;
        sp1C = spC;
        sp18 = spC >> 0x1F;
        temp_ret = fn_801DF824();
        sp24 = (u32) (u64) temp_ret;
        sp20 = temp_ret;
        temp_ret_2 = fn_801DF7B4();
        sp2C = (u32) (u64) temp_ret_2;
        sp28 = temp_ret_2;
        fn_801DBDE8((s32) &self->pad_04C[0xFCC], (s32) &sp10, (s32) &sp20, (s32) &sp30);
        if ((s32) M2C_FIELD(temp_r31, s32 *, 0x24) < sp34) {
            M2C_FIELD(temp_r31, s32 *, 0x24) = sp34;
            M2C_FIELD(temp_r31, s32 *, 0x28) = sp3C;
        }
    }
    arg1->f_000 = M2C_FIELD(temp_r31, s32 *, 0x24);
    arg2->f_000 = M2C_FIELD(temp_r31, s32 *, 0x28);
    return 0;
}
