#include "types.h"

extern const f32 lbl_12_rodata_3C4[];
extern const f32 lbl_12_rodata_3B8[];
extern const f32 lbl_12_rodata_494[];
extern const f32 lbl_12_rodata_498[];
extern const f32 lbl_12_rodata_478[];
extern const f32 lbl_12_rodata_47C[];
extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D2A4(s32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_801621B0(s32, f32);

void fn_12_9290(u8 *arg0) {
    f32 t;

    t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_3C4[0]);
    if (*(f32 *) (arg0 + 0x184) < t) {
        t = *(f32 *) (arg0 + 0x184);
    }
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_3B8[0], lbl_12_rodata_494[0], lbl_12_rodata_498[0]);
    if (*(s32 *) (arg0 + 0x1F4) != 0) {
        fn_8015D2A4(*(s32 *) (arg0 + 0x1F4));
    }
    fn_801621B0(0x5BC, t);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_3B8[0], lbl_12_rodata_478[0], lbl_12_rodata_47C[0]);
    if (*(s32 *) (arg0 + 0x1F8) != 0) {
        fn_8015D2A4(*(s32 *) (arg0 + 0x1F8));
    }
    fn_801621B0(0x5BD, t);
    fn_8015CD98();
}
