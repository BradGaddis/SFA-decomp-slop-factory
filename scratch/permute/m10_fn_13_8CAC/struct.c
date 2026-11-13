#include "types.h"
extern u8 lbl_13_bss_478[];
extern void fn_8001FD28(void *);
extern void fn_8001FCF0(void *);
extern void fn_800932F4(s32, void *, s16, void *, void *);
void fn_13_8CAC(u8 *self) {
    struct S { u8 pad[0x192c]; s16 f[2]; } *b = (struct S *) lbl_13_bss_478;
    fn_8001FD28(self);
    fn_800932F4(*(s32 *) (self + 0xa8), self + 0x40, b->f[1], lbl_13_bss_478 + 0x10ec, lbl_13_bss_478 + 0x150c);
    fn_8001FCF0(self);}
