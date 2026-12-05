#include "types.h"

extern s32 lbl_12_rodata_7A8;
extern s32 lbl_12_rodata_7AC;
extern s32 lbl_12_rodata_7B0;
extern s32 lbl_12_rodata_7B4;
extern const f32 lbl_12_rodata_7E0;
extern f32 lbl_12_rodata_7E4;
extern f32 lbl_12_rodata_7D8;
extern f32 lbl_12_rodata_7DC;
extern f32 lbl_12_rodata_7FC;
extern f32 lbl_12_rodata_804;
extern f32 lbl_12_rodata_820;
extern f32 lbl_12_rodata_824;
extern f32 lbl_12_rodata_828;
extern f32 lbl_12_rodata_7F8;
extern f32 lbl_12_rodata_7B8;

extern void fn_800D335C(void *, void *, void *, u32, u32, u32, u32, u32, f32);
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_800D1834(void *, void *, s32);
extern void fn_800EFBD0(void *, s32, f32, f32);
extern void fn_800EFA48(void *, s32, void *, void *);
extern void fn_800EF830(void *, s32, f32, f32);
extern void fn_800EF7EC(void *, s32, f32, f32);

void fn_12_122CC(u8 *arg0) {
    u8 *temp_r11;
    u32 sp58[2];
    u32 sp50[2];
    u32 sp48[2];
    u32 sp40[2];
    u32 sp38[2];
    u32 sp30[2];
    u32 sp28[2];
    u32 sp20[2];
    u32 sp18[2];
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 d;
    void *p;
    void *obj;

    temp_r11 = *(u8 **) (arg0 + 0x10);
    sp14 = lbl_12_rodata_7A8;
    *(f32 *) (arg0 + 0x16C) = *(f32 *) (arg0 + 0x70);
    *(f32 *) (arg0 + 0x170) = *(f32 *) (arg0 + 0x74);
    *(f32 *) (arg0 + 0x174) = *(f32 *) (arg0 + 0x78);
    *(f32 *) (arg0 + 0x178) = *(f32 *) (temp_r11 + 0x80);
    *(f32 *) (arg0 + 0x17C) = *(f32 *) (temp_r11 + 0x84);
    *(f32 *) (arg0 + 0x180) = *(f32 *) (temp_r11 + 0x88);
    fn_800D335C(sp58, arg0 + 0x154, arg0, 0x2A0, 0, 0, 0, 1, lbl_12_rodata_7E0);
    {
        u8 ok;

        ok = 0;
        if (*(void **) (arg0 + 0x154) != NULL) {
            if (*(u32 *) *(void **) (arg0 + 0x154) == *(u32 *) (arg0 + 0x158)) {
                ok = 1;
            }
        }
        if (ok == 0) {
            goto block_11;
        }
        d = lbl_12_rodata_7D8;
        sp50[0] = *(u32 *) (arg0 + 0x154);
        sp50[1] = *(u32 *) (arg0 + 0x158);
        fn_800D32DC(sp50, 1, d, d);
        sp10 = lbl_12_rodata_7AC;
        sp48[0] = *(u32 *) (arg0 + 0x154);
        sp48[1] = *(u32 *) (arg0 + 0x158);
        fn_800D1834(sp48, &sp10, -1);
        {
            u8 ok2;

            ok2 = 0;
            if (*(void **) (arg0 + 0x154) != NULL) {
                if (*(u32 *) *(void **) (arg0 + 0x154) == *(u32 *) (arg0 + 0x158)) {
                    ok2 = 1;
                }
            }
            if (ok2 != 0) {
                p = *(void **) (arg0 + 0x154);
            } else {
                p = NULL;
            }
        }
        obj = *(void **) ((u8 *) p + 0x1D8);
        fn_800EFBD0(obj, 0, lbl_12_rodata_7B8, lbl_12_rodata_820);
        fn_800EFA48(obj, 1, &sp14, arg0 + 0x16C);
        fn_800EF830(obj, 4, lbl_12_rodata_7E0, lbl_12_rodata_824);
        fn_800EF7EC(obj, 0, lbl_12_rodata_7E4, lbl_12_rodata_7DC);
    }
block_11:
    fn_800D335C(sp40, arg0 + 0x15C, arg0, 0x2A0, 0, 0, 0, 1, lbl_12_rodata_7E0);
    {
        u8 ok;

        ok = 0;
        if (*(void **) (arg0 + 0x15C) != NULL) {
            if (*(u32 *) *(void **) (arg0 + 0x15C) == *(u32 *) (arg0 + 0x160)) {
                ok = 1;
            }
        }
        if (ok == 0) {
            goto block_22;
        }
        sp38[0] = *(u32 *) (arg0 + 0x15C);
        sp38[1] = *(u32 *) (arg0 + 0x160);
        d = lbl_12_rodata_7D8;
        fn_800D32DC(sp38, 1, d, d);
        spC = lbl_12_rodata_7B0;
        sp30[0] = *(u32 *) (arg0 + 0x15C);
        sp30[1] = *(u32 *) (arg0 + 0x160);
        fn_800D1834(sp30, &spC, -1);
        {
            u8 ok2;

            ok2 = 0;
            if (*(void **) (arg0 + 0x15C) != NULL) {
                if (*(u32 *) *(void **) (arg0 + 0x15C) == *(u32 *) (arg0 + 0x160)) {
                    ok2 = 1;
                }
            }
            if (ok2 != 0) {
                p = *(void **) (arg0 + 0x15C);
            } else {
                p = NULL;
            }
        }
        obj = *(void **) ((u8 *) p + 0x1D8);
        fn_800EFBD0(obj, 0, lbl_12_rodata_7B8, lbl_12_rodata_828);
        fn_800EFA48(obj, 1, &sp14, arg0 + 0x16C);
        fn_800EF830(obj, 5, lbl_12_rodata_804, lbl_12_rodata_7FC);
    }
block_22:
    fn_800D335C(sp28, arg0 + 0x164, arg0, 0x2A0, 0, 0, 0, 1, lbl_12_rodata_7E0);
    {
        u8 ok;

        ok = 0;
        if (*(void **) (arg0 + 0x164) != NULL) {
            if (*(u32 *) *(void **) (arg0 + 0x164) == *(u32 *) (arg0 + 0x168)) {
                ok = 1;
            }
        }
        if (ok == 0) {
            return;
        }
        sp20[0] = *(u32 *) (arg0 + 0x164);
        sp20[1] = *(u32 *) (arg0 + 0x168);
        d = lbl_12_rodata_7D8;
        fn_800D32DC(sp20, 1, d, d);
        sp8 = lbl_12_rodata_7B4;
        sp18[0] = *(u32 *) (arg0 + 0x164);
        sp18[1] = *(u32 *) (arg0 + 0x168);
        fn_800D1834(sp18, &sp8, -1);
        {
            u8 ok2;

            ok2 = 0;
            if (*(void **) (arg0 + 0x164) != NULL) {
                if (*(u32 *) *(void **) (arg0 + 0x164) == *(u32 *) (arg0 + 0x168)) {
                    ok2 = 1;
                }
            }
            if (ok2 != 0) {
                p = *(void **) (arg0 + 0x164);
            } else {
                p = NULL;
            }
        }
        obj = *(void **) ((u8 *) p + 0x1D8);
        fn_800EFBD0(obj, 0, lbl_12_rodata_7B8, lbl_12_rodata_7F8);
        fn_800EFA48(obj, 1, &sp14, arg0 + 0x16C);
        fn_800EF830(obj, 7, lbl_12_rodata_7E0, lbl_12_rodata_7E0);
    }
}
