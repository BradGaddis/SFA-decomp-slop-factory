#include "types.h"

extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015CD34(void);
extern void fn_8015D660(u32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D2A4(s32);
extern void fn_8015D484(s32);
extern void fn_801621B0(s32, f32);
extern void fn_8015CD98(void);
extern f32 lbl_12_rodata_3C4[];
extern f32 lbl_12_rodata_4A0[];
extern f32 lbl_12_rodata_4A4[];
extern f32 lbl_12_rodata_4A8[];
extern f32 lbl_12_rodata_4AC[];

void fn_12_96DC(u8 *arg0) {
    f32 t;
    f32 m;
    s32 i;
    s32 sel;

    t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_3C4[0]);
    m = *(f32 *) (arg0 + 0x184);
    if (m < t) {
        t = m;
    }
    for (i = 0; i < 4; i++) {
        fn_8015CD34();
        if (i & 1) {
            fn_8015D660(0x8000);
        }
        fn_8015D840(lbl_12_rodata_4A0[0],
                    i < 2 ? lbl_12_rodata_4A4[0] : lbl_12_rodata_4A8[0],
                    lbl_12_rodata_4AC[0]);
        if (*(s32 *) (arg0 + 0x200) != 0) {
            fn_8015D2A4(*(s32 *) (arg0 + 0x200) * (i < 2 ? 1 : -1));
        }
        if (*(s32 *) (arg0 + 0x204) != 0) {
            fn_8015D484(*(s32 *) (arg0 + 0x204));
        }
        if (*(s32 *) (arg0 + 0x208) != 0) {
            fn_8015D660(*(s32 *) (arg0 + 0x208));
        }
        sel = 0x57F;
        if (i < 2) {
            sel = 0x57E;
        }
        fn_801621B0(sel, t);
        fn_8015CD98();
    }
}
