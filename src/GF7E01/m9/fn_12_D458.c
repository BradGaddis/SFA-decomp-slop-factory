#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_6B0[];
extern const f32 lbl_12_rodata_698[];
extern const f32 lbl_12_rodata_6B4[];
extern const f32 lbl_12_rodata_68C[];
extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D2A4(s32);
extern void fn_8015D660(s32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_801621B0(s32, f32);

void fn_12_D458(u8 *arg0) {
    s32 i;
    f32 t;

    t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_68C[0]);
    if (*(f32 *) (arg0 + 0x184) < t) {
        t = *(f32 *) (arg0 + 0x184);
    }
    fn_8015CD34();
    if (*(s32 *) (arg0 + 0x200) != 0) {
        fn_8015D660(*(s32 *) (arg0 + 0x200));
    }
    fn_801621B0(0x627, t);
    fn_8015CD98();
    for (i = 0; i < 4; i++) {
        fn_8015CD34();
        if (*(s32 *) (arg0 + 0x1FC) != 0) {
            fn_8015D660(*(s32 *) (arg0 + 0x1FC));
        }
        fn_8015D840(lbl_12_rodata_6B0[0], lbl_12_rodata_698[0], lbl_12_rodata_6B4[0]);
        if (*(s32 *) (arg0 + 0x1FC) != 0) {
            fn_8015D2A4(*(s32 *) (arg0 + 0x1FC));
        }
        fn_801621B0(0x623, t);
        fn_8015CD98();
        fn_8015D660(0x4000);
    }
}
