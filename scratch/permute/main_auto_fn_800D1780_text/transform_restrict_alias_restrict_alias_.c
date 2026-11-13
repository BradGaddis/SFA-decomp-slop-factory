#include "types.h"

typedef struct S_auto_fn_800D1780_text_0 {
    u8 * f_000;
    s32 f_004;
} S_auto_fn_800D1780_text_0;
extern void fn_800D5908(s32, s32, s32, s32, s32, s32, s32, s32);
extern const s32 lbl_8038B69C;

void fn_800D1780(S_auto_fn_800D1780_text_0 * __restrict arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    S_auto_fn_800D1780_text_0 *self = arg0;
    s32 sp14;
    u8 *sp10;
    u8 *unkspF;
    u8 *unkspE;
    u8 *unkspD;
    s32 spC;                                        /* compiler-managed */
    s32 sp8;
    s32 temp_r3;
    u8 *temp_r10;
    u8 *var_r3;
    u8 var_r5;
    u8 var_r9;

    temp_r10 = self->f_000;
    var_r9 = 0;
    temp_r3 = self->f_004;
    sp10 = temp_r10;
    spC = lbl_8038B69C;
    spC = (s8) arg1;
    unkspD = (unsigned char *) ((s8) arg2);
    unkspE = (unsigned char *) ((s8) arg3);
    unkspF = (unsigned char *) ((s8) arg4);
    sp14 = temp_r3;
    if ((temp_r10 != NULL) && ((u32) *temp_r10 == (u32) temp_r3)) {
        var_r9 = 1;
    }
    if (var_r9 != 0) {
        var_r5 = 0;
        sp8 = (s32) spC;
        if ((sp10 != NULL) && ((u32) *sp10 == (u32) sp14)) {
            var_r5 = 1;
        }
        if (var_r5 != 0) {
            var_r3 = sp10;
        } else {
            var_r3 = NULL;
        }
        fn_800D5908((s32) var_r3, (s32) &sp8, arg5, arg3, arg4, arg5, (s32) var_r9, (s32) temp_r10);
    }
}
