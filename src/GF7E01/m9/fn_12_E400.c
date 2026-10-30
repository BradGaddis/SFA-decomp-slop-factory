#include "types.h"

extern const f32 lbl_12_rodata_68C[];
extern const f32 lbl_12_rodata_6CC[];
extern const f32 lbl_12_rodata_6D8[];
extern const f32 lbl_12_rodata_6DC[];
extern const f32 lbl_12_rodata_6E0[];
extern const f32 lbl_12_rodata_678[];
extern const f32 lbl_12_rodata_6E4[];
extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D2A4(s32);
extern void fn_8015D660(s32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_801621B0(s32, f32);

void fn_12_E400(u8 *arg0) {
    f32 t;

    t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_68C[0]);
    if (*(f32 *) (arg0 + 0x184) < t) {
        t = *(f32 *) (arg0 + 0x184);
    }
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_6CC[0], lbl_12_rodata_6D8[0], lbl_12_rodata_6DC[0]);
    fn_8015D660(-0xE38);
    if (*(s32 *) (arg0 + 0x1F4) != 0) {
        fn_8015D2A4(*(s32 *) (arg0 + 0x1F4));
    }
    fn_801621B0(0x61C, t);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_6E0[0], lbl_12_rodata_6D8[0], lbl_12_rodata_6DC[0]);
    fn_8015D660(0xE38);
    if (*(s32 *) (arg0 + 0x1F4) != 0) {
        fn_8015D2A4(*(s32 *) (arg0 + 0x1F4));
    }
    fn_801621B0(0x61D, t);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_678[0], lbl_12_rodata_6E0[0], lbl_12_rodata_6E4[0]);
    if (*(s32 *) (arg0 + 0x1F4) != 0) {
        fn_8015D2A4(-*(s32 *) (arg0 + 0x1F4));
    }
    fn_801621B0(0x61E, t);
    fn_8015CD98();
}
