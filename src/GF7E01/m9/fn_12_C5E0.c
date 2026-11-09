#include "types.h"

typedef struct {
    void *p;
    u32 id;
} Entry;

typedef struct {
    u8 pad[0x2C];
    void *p;
    u32 id;
} Row;

extern void fn_80106FBC(void *);
extern void fn_8003CFD0(void *, void *);
extern u8 *fn_80110358(u8);
extern void fn_80122B14(void *);
extern void fn_801243BC(void *);
extern s32 fn_800911D4(s32, void *, s32, s32, f32, f32);
extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_8001DA20(s32, void *);
extern void fn_8015E904(void *, void *);
extern void fn_800315D8(void *, void *, f32, s32);
extern void fn_80123F20(void *, void *);
extern void fn_800D27A8(void *, f32);
extern void fn_80091020(s32);
extern void fn_800D31D8(void *, u32, f32);
extern void fn_8012270C(void *, void *);
extern f32 fn_8015ECE4(void *);
extern f32 fn_8015ECBC(void *, void *);
extern void fn_80024194(void *, void *);
extern void fn_8015E874(void *, void *, void *);
extern void fn_8008C92C(void *, void *, void *, void *, void *, s32, s32);
extern void fn_80124060(void *, void *, s32, f32);
extern void fn_80123D9C(void *, u32, s32, s32);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_80121A08(void *, s32);

extern u8 lbl_12_rodata_658[];
extern const f32 lbl_12_rodata_664;
extern const f32 lbl_12_rodata_66C;
extern const f32 lbl_12_rodata_678;
extern const f32 lbl_12_rodata_67C;
extern const f32 lbl_12_rodata_680;
extern const f32 lbl_12_rodata_684;
extern const f32 lbl_12_rodata_688;
extern const f32 lbl_12_rodata_68C;
extern const f32 lbl_12_rodata_690;
extern const f32 lbl_12_rodata_694;
extern const f32 lbl_12_rodata_698;
extern const f32 lbl_12_rodata_69C;
extern const f32 lbl_12_rodata_6A0;
extern const f32 lbl_12_rodata_6A4;
extern f64 lbl_12_rodata_6A8;
extern u8 lbl_80223CE8[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;

void fn_12_C5E0(u8 *arg0)
{
    u8 frame[0x110] __attribute__((aligned(16)));
    u8 ok;
    u8 *p;
    Entry *en;
    u8 *q;
    f32 v31;
    f32 v30;
    f32 v29;
    f32 s;
    f32 len;
    f32 dot;
    f32 d;
    f32 dx;
    f32 dy;
    f32 dz;

    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        M2C_FIELD(arg0, u16 *, 6) = M2C_FIELD(arg0, u16 *, 6) & ~2;
    } else if ((M2C_FIELD(arg0, u16 *, 0x100) & 0x100) &&
               (M2C_FIELD(arg0, u16 *, 0x100) & 0x1000)) {
        M2C_FIELD(arg0, u16 *, 6) = M2C_FIELD(arg0, u16 *, 6) | 2;
    } else {
        M2C_FIELD(arg0, u16 *, 6) = M2C_FIELD(arg0, u16 *, 6) & ~2;
    }
    fn_80106FBC(frame + 0x90);

    if ((M2C_FIELD(arg0, u16 *, 0x100) & 0x100) == 0) {
        if (M2C_FIELD(arg0, u8 *, 0x1F8) == 7) {
            fn_8003CFD0(lbl_802B2900, arg0);
            return;
        }
    }

    if ((s8)M2C_FIELD(arg0, u8 *, 0x204) != 0) {
        M2C_FIELD(arg0, u32 *, 0x200) = M2C_FIELD(arg0, u32 *, 0x200) * -1;
    }
    M2C_FIELD(arg0, s32 *, 0x200) =
        (s32)(lbl_12_rodata_680 * lbl_80385B08 +
              (f32)M2C_FIELD(arg0, s32 *, 0x200));

    p = fn_80110358(M2C_FIELD(arg0, u8 *, 0x206));
    if (p != 0) {
        if ((s8)M2C_FIELD(arg0, u8 *, 0x207) == 0) {
            M2C_FIELD(arg0, u8 *, 0x207) = M2C_FIELD(arg0, u8 *, 0x206);
            *(f32 *)(arg0 + 0x11C) = lbl_12_rodata_664;
            M2C_FIELD(arg0, u8 *, 0x1F8) = 6;
        }
        v31 = *(f32 *)(p + 0x80);
        v30 = *(f32 *)(p + 0x84);
        v29 = *(f32 *)(p + 0x88);
    } else if ((s8)M2C_FIELD(arg0, u8 *, 0x207) != 0) {
        M2C_FIELD(arg0, u8 *, 0x1F8) = 7;
        M2C_FIELD(arg0, s8 *, 0x207) = -1;
    } else {
        en = (Entry *)(lbl_802A2D20 + (M2C_FIELD(arg0, u8 *, 0x206) << 4) + 0x2C);
        q = (u8 *)en->p;
        if ((q != 0) && (*(u32 *)q == en->id)) {
        } else {
            q = 0;
        }
        if (q != 0) {
            M2C_FIELD(arg0, u8 *, 0x1F8) = 7;
        }
    }

    M2C_FIELD(frame, s32 *, 0x80) = M2C_FIELD(lbl_12_rodata_658, s32 *, 0);
    M2C_FIELD(frame, s32 *, 0x84) = M2C_FIELD(lbl_12_rodata_658, s32 *, 4);
    M2C_FIELD(frame, s32 *, 0x88) = M2C_FIELD(lbl_12_rodata_658, s32 *, 8);

    switch (M2C_FIELD(arg0, u8 *, 0x1F8)) {
    default:
    case 0:
        *(f32 *)(arg0 + 0x180) += *(f32 *)(arg0 + 0x1F4) * lbl_80385B08;
        if (*(f32 *)(arg0 + 0x180) > *(f32 *)(arg0 + 0x1F4)) {
            *(f32 *)(arg0 + 0x180) = *(f32 *)(arg0 + 0x1F4);
        }
        fn_80122B14(arg0);
        if (M2C_FIELD(arg0, u16 *, 0x100) & 0x800) {
            *(f32 *)(arg0 + 0x180) = lbl_12_rodata_678;
            *(f32 *)(arg0 + 0x1F0) = lbl_12_rodata_684;
            M2C_FIELD(arg0, u8 *, 0x1F8) = 1;
            *(f32 *)(arg0 + 0x15C) = *(f32 *)(frame + 0x90);
            *(f32 *)(arg0 + 0x160) = *(f32 *)(frame + 0x94);
            *(f32 *)(arg0 + 0x164) = *(f32 *)(frame + 0x98);
        }
        break;

    case 1:
        fn_801243BC(arg0 + 0xE8);
        *(f32 *)(arg0 + 0x80) += *(f32 *)(frame + 0x90) - *(f32 *)(arg0 + 0x15C);
        *(f32 *)(arg0 + 0x84) += *(f32 *)(frame + 0x94) - *(f32 *)(arg0 + 0x160);
        *(f32 *)(arg0 + 0x88) += *(f32 *)(frame + 0x98) - *(f32 *)(arg0 + 0x164);
        s = *(f32 *)(arg0 + 0x180) * lbl_80385B08;
        dx = *(f32 *)(arg0 + 0x110) * s;
        dy = *(f32 *)(arg0 + 0x114) * s;
        dz = *(f32 *)(arg0 + 0x118) * s;
        *(f32 *)(arg0 + 0x80) += dx;
        *(f32 *)(arg0 + 0x84) += dy;
        *(f32 *)(arg0 + 0x88) += dz;
        *(f32 *)(arg0 + 0x15C) = *(f32 *)(frame + 0x90);
        *(f32 *)(arg0 + 0x160) = *(f32 *)(frame + 0x94);
        *(f32 *)(arg0 + 0x164) = *(f32 *)(frame + 0x98);
        *(f32 *)(arg0 + 0x180) -=
            (lbl_12_rodata_688 * *(f32 *)(arg0 + 0x1F4)) * lbl_80385B08;
        if (*(f32 *)(arg0 + 0x180) <= lbl_12_rodata_678) {
            *(f32 *)(arg0 + 0x180) = lbl_12_rodata_678;
            *(f32 *)(arg0 + 0x1F0) = lbl_12_rodata_684;
            M2C_FIELD(arg0, u8 *, 0x1F8) = 2;
        }
        break;

    case 2:
        M2C_FIELD(arg0, s32 *, 0x214) =
            fn_800911D4(0xB5, arg0 + 0x80, 0, 0, lbl_12_rodata_678,
                        lbl_12_rodata_68C);
        ok = 0;
        if ((M2C_FIELD(arg0, u32 **, 0x208) != 0) &&
            (*(u32 *)M2C_FIELD(arg0, u32 **, 0x208) ==
             M2C_FIELD(arg0, u32 *, 0x20C))) {
            ok = 1;
        }
        if (!ok) {
            M2C_FIELD(frame, s32 *, 0x30) = 0;
            M2C_FIELD(frame, s32 *, 0x34) = -1;
            fn_800D335C(frame + 0x28, frame + 0x30, arg0, 0x8A, frame + 0x80,
                        0, 0, 1, lbl_12_rodata_684);
            M2C_FIELD(frame, s32 *, 0x20) = M2C_FIELD(frame, s32 *, 0x30);
            M2C_FIELD(frame, s32 *, 0x24) = M2C_FIELD(frame, s32 *, 0x34);
            fn_800D2EF8(frame + 0x20, arg0 + 0x40);
            fn_800D335C(frame + 0x18, arg0 + 0x208, arg0, 0x89, frame + 0x80,
                        0, 0, 1, lbl_12_rodata_678);
            M2C_FIELD(frame, s32 *, 0x10) = M2C_FIELD(arg0, s32 *, 0x208);
            M2C_FIELD(frame, s32 *, 0x14) = M2C_FIELD(arg0, s32 *, 0x20C);
            fn_800D2EF8(frame + 0x10, arg0 + 0x40);
        }
        M2C_FIELD(arg0, u8 *, 0x1F8) = 3;
        /* fall through */

    case 3:
        M2C_FIELD(arg0, s32 *, 0x200) =
            (s32)(lbl_12_rodata_680 * lbl_80385B08 +
                  (f32)M2C_FIELD(arg0, s32 *, 0x200));
        M2C_FIELD(arg0, s32 *, 0x1FC) =
            (s32)((f32)M2C_FIELD(arg0, s32 *, 0x1FC) -
                  lbl_12_rodata_690 * lbl_80385B08);
        if (M2C_FIELD(arg0, s32 *, 0x1FC) < -0x2000) {
            M2C_FIELD(arg0, s32 *, 0x1FC) = -0x2000;
        }
        fn_801243BC(arg0 + 0xE8);
        *(f32 *)(arg0 + 0x80) += *(f32 *)(frame + 0x90) - *(f32 *)(arg0 + 0x15C);
        *(f32 *)(arg0 + 0x84) += *(f32 *)(frame + 0x94) - *(f32 *)(arg0 + 0x160);
        *(f32 *)(arg0 + 0x88) += *(f32 *)(frame + 0x98) - *(f32 *)(arg0 + 0x164);
        *(f32 *)(arg0 + 0x15C) = *(f32 *)(frame + 0x90);
        *(f32 *)(arg0 + 0x160) = *(f32 *)(frame + 0x94);
        *(f32 *)(arg0 + 0x164) = *(f32 *)(frame + 0x98);
        if (*(f32 *)(arg0 + 0x1F0) > lbl_12_rodata_678) {
            fn_8001DA20(0, frame + 0x70);
            *(f32 *)(frame + 0x70) -= *(f32 *)(arg0 + 0x80);
            *(f32 *)(frame + 0x74) -= *(f32 *)(arg0 + 0x84);
            *(f32 *)(frame + 0x78) -= *(f32 *)(arg0 + 0x88);
            fn_8015E904(frame + 0x70, frame + 0x70);
            fn_800315D8(arg0 + 0x110, frame + 0x70, lbl_12_rodata_694, 0x44C);
            fn_8015E904(arg0 + 0x110, arg0 + 0x110);
            fn_80123F20(arg0 + 0x90, arg0 + 0x110);
            ok = 0;
            if ((M2C_FIELD(arg0, u32 **, 0x208) != 0) &&
                (*(u32 *)M2C_FIELD(arg0, u32 **, 0x208) ==
                 M2C_FIELD(arg0, u32 *, 0x20C))) {
                ok = 1;
            }
            if (ok) {
                *(f32 *)(arg0 + 0x210) += lbl_12_rodata_698 * lbl_80385B08;
                M2C_FIELD(frame, s32 *, 0x8) = M2C_FIELD(arg0, s32 *, 0x208);
                M2C_FIELD(frame, s32 *, 0xc) = M2C_FIELD(arg0, s32 *, 0x20C);
                fn_800D27A8(frame + 0x8, *(f32 *)(arg0 + 0x210));
            }
            *(f32 *)(arg0 + 0x1F0) -= lbl_80385B08;
        } else {
            *(f32 *)(arg0 + 0x1F0) = lbl_12_rodata_67C;
            M2C_FIELD(arg0, u8 *, 0x1F8) = 4;
        }
        break;

    case 4:
        fn_801243BC(arg0 + 0xE8);
        *(f32 *)(arg0 + 0x80) += *(f32 *)(frame + 0x90) - *(f32 *)(arg0 + 0x15C);
        *(f32 *)(arg0 + 0x84) += *(f32 *)(frame + 0x94) - *(f32 *)(arg0 + 0x160);
        *(f32 *)(arg0 + 0x88) += *(f32 *)(frame + 0x98) - *(f32 *)(arg0 + 0x164);
        *(f32 *)(arg0 + 0x15C) = *(f32 *)(frame + 0x90);
        *(f32 *)(arg0 + 0x160) = *(f32 *)(frame + 0x94);
        *(f32 *)(arg0 + 0x164) = *(f32 *)(frame + 0x98);
        fn_80123F20(arg0 + 0x90, arg0 + 0x110);
        if (*(f32 *)(arg0 + 0x1F0) < lbl_12_rodata_678) {
            fn_80091020(M2C_FIELD(arg0, s32 *, 0x214));
            M2C_FIELD(arg0, s32 *, 0x214) = -1;
            ok = 0;
            if ((M2C_FIELD(arg0, u32 **, 0x208) != 0) &&
                (*(u32 *)M2C_FIELD(arg0, u32 **, 0x208) ==
                 M2C_FIELD(arg0, u32 *, 0x20C))) {
                ok = 1;
            }
            if (ok) {
                fn_800D31D8(arg0 + 0x208, 1, lbl_12_rodata_67C);
            }
            *(f32 *)(frame + 0x60) = *(f32 *)(frame + 0x80);
            *(f32 *)(frame + 0x64) = *(f32 *)(frame + 0x84);
            *(f32 *)(frame + 0x68) = *(f32 *)(frame + 0x88);
            fn_8012270C(arg0, frame + 0x60);
            *(f32 *)(arg0 + 0x11C) = lbl_12_rodata_678;
            *(f32 *)(arg0 + 0x1F0) = lbl_12_rodata_678;
        } else if (*(f32 *)(arg0 + 0x1F0) >= lbl_12_rodata_688) {
            *(f32 *)(arg0 + 0x1F0) += lbl_80385B08;
            M2C_FIELD(arg0, s32 *, 0x1FC) =
                (s32)(lbl_12_rodata_69C * lbl_80385B08 +
                      (f32)M2C_FIELD(arg0, s32 *, 0x1FC));
            if (M2C_FIELD(arg0, s32 *, 0x1FC) > 0) {
                M2C_FIELD(arg0, s32 *, 0x1FC) = 0;
            }
        } else {
            *(f32 *)(arg0 + 0x1F0) = lbl_12_rodata_684;
            M2C_FIELD(arg0, u8 *, 0x1F8) = 2;
        }
        break;

    case 5:
        break;

    case 7:
        fn_801243BC(arg0 + 0xE8);
        if (*(f32 *)(arg0 + 0x180) < *(f32 *)(arg0 + 0x1F4)) {
            *(f32 *)(arg0 + 0x180) += *(f32 *)(arg0 + 0x1F4) * lbl_80385B08;
        }
        s = *(f32 *)(arg0 + 0x180) * lbl_80385B08;
        *(f32 *)(frame + 0x70) = *(f32 *)(arg0 + 0x110) * s;
        *(f32 *)(frame + 0x74) = *(f32 *)(arg0 + 0x114) * s;
        *(f32 *)(frame + 0x78) = *(f32 *)(arg0 + 0x118) * s;
        *(f32 *)(arg0 + 0x80) += *(f32 *)(frame + 0x70);
        *(f32 *)(arg0 + 0x84) += *(f32 *)(frame + 0x74);
        *(f32 *)(arg0 + 0x88) += *(f32 *)(frame + 0x78);
        fn_80123F20(arg0 + 0x90, arg0 + 0x110);
        M2C_FIELD(arg0, s16 *, 0x1E0) =
            (s16)(lbl_12_rodata_6A0 * (lbl_12_rodata_6A4 * lbl_80385B08) *
                      *(f32 *)(arg0 + 0x180) +
                  (f32)M2C_FIELD(arg0, s16 *, 0x1E0));
        break;

    case 6:
        fn_801243BC(arg0 + 0xE8);
        if ((M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) == 0) {
            M2C_FIELD(arg0, s32 *, 0x1FC) =
                (s32)(lbl_12_rodata_69C * lbl_80385B08 +
                      (f32)M2C_FIELD(arg0, s32 *, 0x1FC));
            if (M2C_FIELD(arg0, s32 *, 0x1FC) > 0) {
                M2C_FIELD(arg0, s32 *, 0x1FC) = 0;
            }
        }
        *(f32 *)(frame + 0x50) = v31;
        *(f32 *)(frame + 0x54) = v30;
        *(f32 *)(frame + 0x58) = v29;
        if (*(f32 *)(arg0 + 0x11C) > lbl_12_rodata_678) {
            *(f32 *)(arg0 + 0x11C) -= lbl_80385B08;
            *(f32 *)(frame + 0x50) -= *(f32 *)(arg0 + 0x80);
            *(f32 *)(frame + 0x54) -= *(f32 *)(arg0 + 0x84);
            *(f32 *)(frame + 0x58) -= *(f32 *)(arg0 + 0x88);
            len = fn_8015ECE4(frame + 0x50);
            fn_8015E904(frame + 0x50, frame + 0x50);
            if (len > *(f32 *)(lbl_80223CE8 + 0xCF8)) {
                dot = fn_8015ECBC(arg0 + 0x110, frame + 0x50);
                if (dot < lbl_12_rodata_66C) {
                    fn_800315D8(arg0 + 0x110, frame + 0x50, lbl_12_rodata_694,
                                0x44C);
                    fn_8015E904(arg0 + 0x110, arg0 + 0x110);
                    *(f32 *)(arg0 + 0x180) -=
                        (lbl_12_rodata_688 * *(f32 *)(arg0 + 0x1F4)) *
                        lbl_80385B08;
                    if (*(f32 *)(arg0 + 0x180) <
                        *(f32 *)(arg0 + 0x1F4) * lbl_80385B08) {
                        *(f32 *)(arg0 + 0x180) =
                            *(f32 *)(arg0 + 0x1F4) * lbl_80385B08;
                    }
                } else if (*(f32 *)(arg0 + 0x180) <
                           *(f32 *)(arg0 + 0x1F4)) {
                    *(f32 *)(arg0 + 0x180) +=
                        *(f32 *)(arg0 + 0x1F4) * lbl_80385B08;
                }
            } else {
                *(f32 *)(arg0 + 0x180) -=
                    (lbl_12_rodata_688 * *(f32 *)(arg0 + 0x1F4)) *
                    lbl_80385B08;
                if (*(f32 *)(arg0 + 0x180) <
                    *(f32 *)(arg0 + 0x1F4) * lbl_80385B08) {
                    *(f32 *)(arg0 + 0x180) =
                        *(f32 *)(arg0 + 0x1F4) * lbl_80385B08;
                }
            }
            s = *(f32 *)(arg0 + 0x180) * lbl_80385B08;
            *(f32 *)(frame + 0x50) = *(f32 *)(arg0 + 0x110) * s;
            *(f32 *)(frame + 0x54) = *(f32 *)(arg0 + 0x114) * s;
            *(f32 *)(frame + 0x58) = *(f32 *)(arg0 + 0x118) * s;
            *(f32 *)(arg0 + 0x80) += *(f32 *)(frame + 0x50);
            *(f32 *)(arg0 + 0x84) += *(f32 *)(frame + 0x54);
            *(f32 *)(arg0 + 0x88) += *(f32 *)(frame + 0x58);
            fn_80024194(arg0, frame + 0x40);
            d = fn_8015ECE4(frame + 0x40);
            if (d != lbl_12_rodata_678) {
                *(f32 *)(frame + 0x40) = lbl_12_rodata_698 * *(f32 *)(frame + 0x40);
                *(f32 *)(frame + 0x44) = lbl_12_rodata_698 * *(f32 *)(frame + 0x44);
                *(f32 *)(frame + 0x48) = lbl_12_rodata_698 * *(f32 *)(frame + 0x48);
                fn_8015E874(arg0 + 0x80, arg0 + 0x80, frame + 0x40);
            }
            fn_80123F20(arg0 + 0x90, arg0 + 0x110);
            M2C_FIELD(arg0, s16 *, 0x1E0) =
                (s16)(lbl_12_rodata_6A0 * (lbl_12_rodata_6A4 * lbl_80385B08) *
                          *(f32 *)(arg0 + 0x180) +
                      (f32)M2C_FIELD(arg0, s16 *, 0x1E0));
            fn_8008C92C(arg0 + 0x80, arg0 + 0x1A0, arg0 + 0x1B8, arg0 + 0x190,
                        arg0, 6, 0);
        } else {
            M2C_FIELD(arg0, u16 *, 0x100) = M2C_FIELD(arg0, u16 *, 0x100) | 0x6000;
        }
        break;
    }

    if ((s8)M2C_FIELD(arg0, u8 *, 0x204) != 0) {
        M2C_FIELD(arg0, u32 *, 0x200) = M2C_FIELD(arg0, u32 *, 0x200) * -1;
    }
    if (((s8)M2C_FIELD(arg0, u8 *, 0xFE) == 1) &&
        ((M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) == 0)) {
        fn_80124060(arg0, arg0 + 0x80, 0x3F, *(f32 *)(lbl_80223CE8 + 0xCF8));
    }
    if ((M2C_FIELD(arg0, u8 *, 0x1F8) != 3) &&
        (*(f32 *)(arg0 + 0x210) > lbl_12_rodata_678)) {
        ok = 0;
        if ((M2C_FIELD(arg0, u32 **, 0x208) != 0) &&
            (*(u32 *)M2C_FIELD(arg0, u32 **, 0x208) ==
             M2C_FIELD(arg0, u32 *, 0x20C))) {
            ok = 1;
        }
        if (!ok) {
            *(f32 *)(arg0 + 0x210) -= lbl_12_rodata_684;
            if (*(f32 *)(arg0 + 0x210) < lbl_12_rodata_678) {
                *(f32 *)(arg0 + 0x210) = lbl_12_rodata_678;
            }
            M2C_FIELD(frame, s32 *, 0x0) = M2C_FIELD(arg0, s32 *, 0x208);
            M2C_FIELD(frame, s32 *, 0x4) = M2C_FIELD(arg0, s32 *, 0x20C);
            fn_800D27A8(frame + 0x0, *(f32 *)(arg0 + 0x210));
        }
    }
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        if (M2C_FIELD(arg0, u16 *, 0x100) & 0x2000) {
            ok = 0;
            if ((M2C_FIELD(arg0, u32 **, 0x208) != 0) &&
                (*(u32 *)M2C_FIELD(arg0, u32 **, 0x208) ==
                 M2C_FIELD(arg0, u32 *, 0x20C))) {
                ok = 1;
            }
            if (ok) {
                fn_800D31D8(arg0 + 0x208, 1, lbl_12_rodata_67C);
            }
            fn_80123D9C(arg0 + 0x80, M2C_FIELD(arg0, u32 *, 0xA8), 0x39, 0x230);
            fn_80121C0C(arg0 + 0x80, arg0 + 0x110, 0xB);
            M2C_FIELD(arg0, u16 *, 0x100) =
                M2C_FIELD(arg0, u16 *, 0x100) & ~0x2000;
            if ((s8)M2C_FIELD(arg0, u8 *, 0x204) != 0) {
                fn_80121A08(arg0 + 0x80, 0x18);
            }
        } else {
            fn_8003CFD0(lbl_802B2900, arg0);
        }
    }
}
