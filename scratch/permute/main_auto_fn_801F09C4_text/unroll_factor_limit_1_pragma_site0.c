#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 sp;

typedef struct S_auto_fn_801F09C4_text_0 {
    u8 pad_000[0x14];
    u8 * f_014;
} S_auto_fn_801F09C4_text_0;
extern s32 fn_801EF50C();
extern void fn_801EF738();
extern void fn_801EF760();
extern void fn_801F042C();
extern void fn_801F0570();
extern u8 lbl_8021C908[];
extern u8 lbl_80298498[];
extern u8 lbl_802985A0[];

void fn_801F09C4(S_auto_fn_801F09C4_text_0 *arg0, s32 arg1) {
    void *sp30;

    sp30 = (void *)(sp - 0x50);
    fn_801EF738();
    fn_801EF760();
}
