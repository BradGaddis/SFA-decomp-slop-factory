#include "types.h"

typedef struct {
    f32 x, y, z;
} __attribute__((aligned(16))) Vec3;

typedef struct {
    s32 a, b;
} Pair;

extern u8 lbl_12_data_538[];
extern u8 lbl_80223CE8[];
extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_860;
extern const f32 lbl_12_rodata_86C;
extern const f32 lbl_12_rodata_870;
extern const f32 lbl_12_rodata_87C;
extern const f32 lbl_12_rodata_898;
extern const f32 lbl_12_rodata_8A4;
extern const f32 lbl_12_rodata_8BC;
extern const f32 lbl_12_rodata_8C8;
extern const f32 lbl_12_rodata_8E0;
extern const f32 lbl_12_rodata_8E4;
extern f32 lbl_80385B08;

extern void fn_8003CFD0(void *, void *);
extern void fn_80106FBC(void *);
extern void fn_8001DA20(s32, void *);
extern void fn_8015E8A8(Vec3 *, Vec3 *, Vec3 *);
extern f32 fn_8015ECE4(void *);
extern void fn_80067B58(s32);
extern s32 fn_80067D2C(u32, void *, u32, u32, u32);
extern void fn_801243BC(void *);
extern void fn_8015E8DC(void *, void *);
extern void fn_8015E874(void *, void *, Vec3 *);
extern void fn_8015E904(void *, Vec3 *);
extern f32 fn_80124060(void *, void *, s32, f32);
extern void fn_80024194(void *, void *);
extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32, f32);
extern void fn_8009145C(s32, void *, u32, u32, f32, f32);
extern void fn_800D335C(void *, u32, u32, u32, void *, u32, u32, u32, f32);
extern s32 fn_80015AB8(s32);
extern void fn_12_142EC(u32, void *, void *, Vec3 *, s8, s32, s32, f32);

void fn_12_1455C(u8 *arg0) {
    u8 sp50[0x80] __attribute__((aligned(16)));
    Vec3 sp40;
    Vec3 sp30;
    Vec3 sp20;
    Pair sp10;
    f32 ff;
    f32 q;
    f32 cv;
    f32 dt;
    s32 h;
    s32 i;
    s32 base;
    s32 extra;
    u8 *tbl = lbl_12_data_538;

    if (*(u32 *) (arg0 + 0x1C4) != *(u32 *) (arg0 + 0x10) ||
        *(u32 *) (arg0 + 0x1C8) != *(u32 *) (*(u32 *) (arg0 + 0x10))) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    if (*(u16 *) (arg0 + 0x100) & 0x4000) {
        *(u16 *) (arg0 + 6) &= ~2;
    } else if ((*(u16 *) (arg0 + 0x100) & 0x100) && (*(u16 *) (arg0 + 0x100) & 0x1000)) {
        *(u16 *) (arg0 + 6) |= 2;
    } else {
        *(u16 *) (arg0 + 6) &= ~2;
    }
    fn_80106FBC(sp50);
    if (!(*(u16 *) (arg0 + 0x100) & 0x100) && *(s32 *) (arg0 + 0x17C) < *(s32 *) (sp50 + 0x6C)) {
        *(u16 *) (arg0 + 0x100) |= 0x4000;
        goto after_motion;
    }
    fn_8001DA20(0, &sp40);
    fn_8015E8A8(&sp40, &sp40, (Vec3 *) (arg0 + 0x80));
    if (fn_8015ECE4(&sp40) > lbl_12_rodata_8A4 && *(f32 *) (arg0 + 0x178) < lbl_12_rodata_8E0) {
        h = *(s32 *) (arg0 + 0x174);
        if (h >= 0) {
            fn_80067B58(h);
        }
    } else if (*(s32 *) (arg0 + 0x174) < 0) {
        s32 *tab = (s32 *) (tbl + 0x88);
        *(s32 *) (arg0 + 0x174) = fn_80067D2C(tab[(s8) *(u8 *) (arg0 + 0x180)], arg0, 0,
                                              (u32) (arg0 + 0x40), 0x1801);
    }
    fn_801243BC(arg0 + 0xE8);
    if (!(*(u16 *) (arg0 + 0x100) & 0x4000)) {
        if (*(f32 *) (arg0 + 0x16C) > lbl_12_rodata_870) {
            fn_8015E8DC(&sp30, arg0 + 0x160);
            fn_8015E874(arg0 + 0x80, arg0 + 0x80, &sp30);
            if (*(s8 *) (arg0 + 0x180) != 7) {
                *(f32 *) (arg0 + 0x16C) -= lbl_80385B08;
            }
        }
        if (*(s32 *) (arg0 + 0x174) < 0) {
            s32 t = (s8) *(u8 *) (arg0 + 0x180);
            s32 *ta = (s32 *) (tbl + 0x68);
            s32 *tb = (s32 *) (tbl + 0x38);
            fn_80124060(arg0, arg0 + 0x80,
                        tb[t],
                        *(f32 *) (lbl_80223CE8 + ((u32) ta[t] << 5) + 0x18));
        }
        fn_80024194(arg0, &sp20);
        if (lbl_12_rodata_870 != fn_8015ECE4(&sp20)) {
            fn_8015E874(arg0 + 0x80, arg0 + 0x80, &sp20);
            fn_8015E904(arg0 + 0x160, &sp20);
            *(f32 *) (arg0 + 0x16C) += lbl_80385B08;
        }
    }
after_motion:
    *(s32 *) (arg0 + 0x94) = (s32) ((lbl_12_rodata_8C8 * *(f32 *) (arg0 + 0x170)) / lbl_12_rodata_8E4 * lbl_80385B08 + (f32) *(s32 *) (arg0 + 0x94));
    fn_8008C92C(arg0 + 0x80, arg0 + 0x1A0, arg0 + 0x1B8, arg0 + 0x190, 0, 6, 0, lbl_80385B08);
    if (*(u16 *) (arg0 + 0x100) & 0x4000) {
        if (*(u16 *) (arg0 + 0x100) & 0x2000) {
            base = 0x45;
            ff = lbl_12_rodata_8BC;
            if ((s8) *(u8 *) (arg0 + 0x180) > 1) {
                if ((s8) *(u8 *) (arg0 + 0x180) > 3) {
                    base = 0x47;
                    ff *= lbl_12_rodata_860;
                } else {
                    base = 0x46;
                    ff *= lbl_12_rodata_86C;
                }
            }
            fn_8009145C(base, arg0 + 0x80, 0, 0, lbl_12_rodata_87C, lbl_12_rodata_870);
            fn_800D335C(&sp10, 0, 0, 0x27D, arg0 + 0x80, 0, 0, 1, ff);
            *(u16 *) (arg0 + 0x100) &= ~0x2000;
            if (*(s8 *) (arg0 + 0x180) > 1) {
                i = 0;
                extra = ((s8) *(u8 *) (arg0 + 0x180) > 3) ? 2 : 0;
                for (; i < 4; i++) {
                    fn_12_142EC(*(u32 *) (arg0 + 0x1C4), arg0 + 0x80, arg0 + 0x90, (Vec3 *) (arg0 + 0x160),
                                (s8) (extra + (fn_80015AB8(2) & 1)), 0, *(s32 *) (sp50 + 0x6C),
                                lbl_12_rodata_87C);
                }
            }
            return;
        }
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
