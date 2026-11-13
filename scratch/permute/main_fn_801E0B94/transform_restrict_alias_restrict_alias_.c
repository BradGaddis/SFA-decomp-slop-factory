#include "types.h"

typedef struct S_fn_801E0B94_0 {
    u8 pad_000[0xAC];
    s32 f_0AC;
    u8 pad_0B0[0xE0];
    s32 f_190;
    u8 pad_194[0x18];
    s32 f_1AC;
    s32 f_1B0;
} S_fn_801E0B94_0;
extern M2C_UNK fn_801E0A08();
extern void * fn_801AA628(s32, s32, s32, s32);
extern void fn_801AD590(void *, u32, u32);
extern u8 lbl_8021AD38[];
extern u8 lbl_8021AD40[];

void fn_801E0B94(S_fn_801E0B94_0 * __restrict arg0) {
    S_fn_801E0B94_0 *self = arg0;
    u32 sp14;
    u32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r31;

    if ((u32) self->f_190 != 0U) {
        fn_801E0A08((s32) self);
        temp_r0 = self->f_1AC;
        temp_r31 = self->f_0AC;
        if ((u32) temp_r0 == 0U) {
            fn_801AD590((void *) temp_r31, 0U, 0U);
            return;
        }
        sp8 = temp_r0;
        spC = self->f_1B0;
        if (fn_801AA628((s32) &sp8, (s32) lbl_8021AD38, (s32) lbl_8021AD40, (s32) &sp10) == NULL) {
            fn_801AD590((void *) temp_r31, 0U, 0U);
            return;
        }
        fn_801AD590((void *) temp_r31, sp10, sp14);
    }
}
