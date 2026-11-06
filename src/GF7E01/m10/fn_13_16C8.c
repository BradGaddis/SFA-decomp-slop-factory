#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_80230734_34;
extern f32 lbl_13_rodata_170[];
extern f32 lbl_13_rodata_174[];
extern void fn_8001FDE0(void *);
extern void fn_8001F770(void *);
extern void fn_800D335C(void *, s32, s32, s32, void *, s32, s32, s32, f32);
extern void fn_8009145C(s32, void *, f32, f32, s32, s32);
extern void fn_8003CE84(u8 *, void *);
extern void fn_8003CFD0(u8 *, void *);
extern void fn_80094654(void *, f32);
extern void fn_800940CC(void *, void *, u8 *);
extern s32 fn_13_2538(u32);

void fn_13_16C8(u8 *arg0) {
    u8 buf[0x10];

    fn_8001FDE0(arg0);
    fn_8001F770(arg0);
    if (*(u16 *) (arg0 + 0xE2) != 0) {
        if (*(s16 *) (arg0 + 0xDE) <= 0) {
            fn_800D335C(buf, 0, 0, 0x230, arg0 + 0x80, 0, 0, 1, lbl_13_rodata_170[0]);
            fn_8009145C(0x38, arg0 + 0x80, lbl_13_rodata_170[0], lbl_13_rodata_174[0], 0, 0);
            fn_8003CE84(lbl_802B2900, arg0);
            fn_8003CFD0(lbl_802B2900, arg0);
            return;
        } else {
            fn_8009145C(0x36, arg0 + 0x80, lbl_13_rodata_170[0], lbl_13_rodata_174[0], 0, 0);
            *(u16 *) (arg0 + 0xE2) = 0;
        }
    }
    fn_80094654(arg0 + 0x104, lbl_13_rodata_170[0]);
    fn_800940CC(arg0 + 0x128, arg0 + 0x104, &lbl_80230734_34);
    if (fn_13_2538(*(u16 *) (arg0 + 0x100)) != 0) {
        fn_8003CE84(lbl_802B2900, arg0);
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
