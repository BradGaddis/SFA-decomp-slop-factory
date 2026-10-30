#include "types.h"

extern const f32 lbl_12_rodata_5C8[];
extern const f32 lbl_12_rodata_5B8[];
extern const f32 lbl_12_rodata_5CC[];
extern const f32 lbl_12_rodata_5D0[];
extern const f32 lbl_12_rodata_5D4[];
extern const f32 lbl_12_rodata_594[];
extern const f32 lbl_12_rodata_5D8[];
extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D2A4(s32);
extern void fn_8015D660(s32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_801621B0(s32, f32);

void fn_12_BFCC(u8 *arg0) {
    f32 t;

    t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_5C8[0]);
    if (*(f32 *) (arg0 + 0x184) < t) {
        t = *(f32 *) (arg0 + 0x184);
    }
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_5B8[0], lbl_12_rodata_5CC[0], lbl_12_rodata_5D0[0]);
    fn_8015D660(-0xE38);
    if (*(s32 *) (arg0 + 0x1F0) != 0) {
        fn_8015D2A4(*(s32 *) (arg0 + 0x1F0));
    }
    fn_801621B0(0x5EF, t);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_5D4[0], lbl_12_rodata_5CC[0], lbl_12_rodata_5D0[0]);
    fn_8015D660(0xE38);
    if (*(s32 *) (arg0 + 0x1F0) != 0) {
        fn_8015D2A4(*(s32 *) (arg0 + 0x1F0));
    }
    fn_801621B0(0x5F0, t);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_594[0], lbl_12_rodata_5D4[0], lbl_12_rodata_5D8[0]);
    if (*(s32 *) (arg0 + 0x1F0) != 0) {
        fn_8015D2A4(-*(s32 *) (arg0 + 0x1F0));
    }
    fn_801621B0(0x5F1, t);
    fn_8015CD98();
}
