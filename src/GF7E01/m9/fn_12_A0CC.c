#include "types.h"

extern const f32 lbl_12_rodata_3C4[];
extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D2A4(s32);
extern void fn_8015D660(s32);
extern void fn_801621B0(s32, f32);

void fn_12_A0CC(u8 *arg0) {
    s32 i;
    f32 t;

    t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_3C4[0]);
    if (*(f32 *) (arg0 + 0x184) < t) {
        t = *(f32 *) (arg0 + 0x184);
    }
    for (i = 0; i < 3; i++) {
        fn_8015CD34();
        if (i != 0) {
            fn_8015D660((s32) ((i & 1) ? -1 : 1) * 0x5C71);
        }
        if (*(s32 *) (arg0 + 0x1F4) != 0) {
            fn_8015D2A4(*(s32 *) (arg0 + 0x1F4));
        }
        fn_801621B0(0x57B, t);
        fn_8015CD98();
    }
}
