#include "types.h"

extern u8 *fn_8001DBB8(s32);
extern void fn_8003E14C(s32, void *, void *, s32, f32);
extern u8 lbl_13_data_18[];
extern f32 lbl_13_bss_444;
extern const f32 lbl_13_rodata_188;

typedef struct ARG241C {
    u8 *f_0;
    u8 *f_4;
    u8 *f_8;
} ARG241C;

void fn_13_241C(void) {
    ARG241C a;
    u8 *q = fn_8001DBB8(0);
    a.f_0 = q;
    a.f_4 = q + 0x80;
    a.f_8 = q + 0x90;
    fn_8003E14C(0, lbl_13_data_18, &a, 1, lbl_13_rodata_188);
    lbl_13_bss_444 = lbl_13_rodata_188;
}
