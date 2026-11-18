#include "types.h"

extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_80094D18(void *, s32);
extern void fn_8015D214(void *);
extern void fn_8015EAE8(void *, void *);
extern void fn_8015E8DC(void *, void *, f32);
extern void fn_80020318(void *);
extern void fn_8015D25C(void *);
extern void fn_8015D1C4(void);
extern void fn_80026DFC(void *, void *, void *, s32, void *);
extern void fn_800CF3D0(void *, s32, void *, void *, s32, f32);
extern s32 fn_800203E4(s32);
extern void fn_13_5258(void);
extern void fn_13_5400(void);
extern void fn_13_57FC(void);
extern void fn_13_6464(void);
extern void fn_13_79E0(void);
extern void fn_13_7EA0(void);
extern void fn_13_85E4(void);

extern u32 lbl_13_bss_450[];
extern u8 lbl_13_bss_1DA4[];
extern u8 lbl_13_rodata_4F8[];
extern const f32 lbl_13_rodata_6A0;
extern const f32 lbl_13_rodata_6A8;
extern const f32 lbl_13_rodata_6AC;
extern const f32 lbl_13_rodata_6B0;
extern const f32 lbl_13_rodata_6BC;
extern const f32 lbl_13_rodata_6C8;
extern const f32 lbl_13_rodata_6E0;
extern const f32 lbl_13_rodata_70C;
extern const f32 lbl_13_rodata_710;
extern const f32 lbl_13_rodata_714;
extern u8 lbl_80223480[];
extern u8 lbl_802B2900[];
extern f32 lbl_80385AF8;

typedef struct {
    u8 b7 : 1;
    u8 rest : 7;
} FlagsB0;

void fn_13_5BA0(u8 *arg0) {
    u8 frame[0x60] __attribute__((aligned(16)));
    u8 *tbl;
    u8 *obj;
    u8 *obj2;
    u32 *list;
    s32 i;
    s32 j;
    s32 k;
    u8 v;
    s32 sv;
    s16 t10;
    s16 t14;
    s16 t12;
    u16 e2;

#define frame_f(off) (*(f32 *)(frame + (off)))
#define frame_v(off) (*(void **)(frame + (off)))
#define set_b7(p) (((FlagsB0 *)((u8 *)(p) + 0xB0))->b7 = 1)

    tbl = (u8 *)(*(u32 *)(arg0 + 0x218) + *(s16 *)(arg0 + 0x21E) * 0x18);
    *(s32 *)(arg0 + 0x1F0) = *(s32 *)(tbl + 0x0);
    *(s32 *)(arg0 + 0x1F4) = *(s32 *)(tbl + 0x4);
    *(f32 *)(arg0 + 0x1F8) = *(f32 *)(tbl + 0x8);
    *(f32 *)(arg0 + 0x20C) = lbl_13_rodata_6A0;
    *(f32 *)(arg0 + 0x210) = (lbl_13_rodata_6BC / *(f32 *)(tbl + 0xC)) / lbl_80385AF8;
    *(s32 *)(arg0 + 0x1FC) = *(s32 *)(arg0 + 0x160);
    *(s32 *)(arg0 + 0x200) = *(s32 *)(arg0 + 0x164);
    *(f32 *)(arg0 + 0x204) = *(f32 *)(arg0 + 0x168);
    t10 = *(s16 *)(tbl + 0x10);
    if (t10 > 0) {
        fn_80094D18(lbl_13_bss_1DA4, t10);
    }
    t14 = *(s16 *)(tbl + 0x14);
    if (t14 > 0) {
        e2 = *(u16 *)(arg0 + 0xE2);
        if (e2 >= t14) {
            *(s16 *)(arg0 + 0x1EE) = e2 + 1;
        } else {
            *(s16 *)(arg0 + 0x1EE) = t14;
        }
    }
    switch (*(s16 *)(tbl + 0x12)) {
        case 4:
            *(u8 *)(arg0 + 0x224) = 0;
            list = (u32 *)lbl_13_bss_450[0];
            if ((list == NULL) || (*list != lbl_13_bss_450[1])) {
                list = NULL;
            }
            if (list != NULL) {
                fn_8015D214(arg0 + 0x40);
                fn_8015EAE8(frame, lbl_80223480);
                fn_8015E8DC(frame + 0xC, frame, lbl_13_rodata_70C);
                fn_80020318(frame + 0xC);
                fn_8015D25C(frame + 0x20);
                frame_f(0xC) += *(f32 *)(arg0 + 0x80);
                frame_f(0x10) += *(f32 *)(arg0 + 0x84);
                frame_f(0x14) += *(f32 *)(arg0 + 0x88);
                fn_80026DFC(arg0, frame + 0xC, frame, *(s16 *)(arg0 + 0xF6), list);
                fn_8015E8DC(frame + 0xC, lbl_80223480, lbl_13_rodata_70C);
                fn_800CF3D0(arg0, *(s16 *)(arg0 + 0xF6), arg0 + 0x40, frame + 0xC, 1,
                            lbl_13_rodata_6BC);
            }
            break;
        case 1:
            obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (obj != NULL) {
                fn_8002010C(obj, 1, 0);
                *(void **)(obj + 0x20) = (void *)fn_13_85E4;
                *(f32 *)(obj + 0x84) = lbl_13_rodata_710;
                *(f32 *)(obj + 0x88) = lbl_13_rodata_6A8;
                set_b7(obj);
                *(u16 *)(obj + 0x6) = *(u16 *)(obj + 0x6) & 0xFFFE;
                *(f32 *)(obj + 0xCC) = lbl_13_rodata_6BC;
                *(void **)(obj + 0xC0) = arg0;
                if (arg0 != NULL) {
                    *(s32 *)(obj + 0xC4) = *(s32 *)arg0;
                }
            }
            break;
        case 2:
            obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (obj != NULL) {
                fn_8002010C(obj, 1, 0);
                *(void **)(obj + 0x20) = (void *)fn_13_5400;
                set_b7(obj);
                *(u16 *)(obj + 0x6) = *(u16 *)(obj + 0x6) & 0xFFFE;
                *(f32 *)(obj + 0xCC) = lbl_13_rodata_6E0;
                *(void **)(obj + 0xC0) = arg0;
                if (arg0 != NULL) {
                    *(s32 *)(obj + 0xC4) = *(s32 *)arg0;
                }
                *(f32 *)(obj + 0xE4) = lbl_13_rodata_6C8;
            }
            break;
        case 5:
            obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (obj != NULL) {
                fn_8002010C(obj, 1, 0);
                *(void **)(obj + 0x20) = (void *)fn_13_6464;
                *(s32 *)(obj + 0x24) = 0;
                *(void **)(obj + 0xC0) = arg0;
                if (arg0 != NULL) {
                    *(s32 *)(obj + 0xC4) = *(s32 *)arg0;
                }
                *(u8 *)(obj + 0xAC) = 2;
                *(u16 *)(obj + 0x6) = *(u16 *)(obj + 0x6) & 0xFFFE;
                *(f32 *)(obj + 0x180) = lbl_13_rodata_714;
                *(u8 *)(obj + 0x16E) = 0;
                *(u8 *)(obj + 0x16F) = 1;
                *(u8 *)(obj + 0x170) = 2;
                *(u8 *)(obj + 0x171) = 3;
                *(u8 *)(obj + 0x172) = 4;
                *(u8 *)(obj + 0x173) = 5;
                *(u8 *)(obj + 0x174) = 6;
                *(u8 *)(obj + 0x175) = 7;
                *(u8 *)(obj + 0x176) = 8;
                fn_8015D1C4();
                fn_8015D25C(obj + 0x40);
            }
            break;
        case 6:
            obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (obj != NULL) {
                fn_8002010C(obj, 1, 0);
                *(void **)(obj + 0x20) = (void *)fn_13_7EA0;
                *(s32 *)(obj + 0x2C) = 0;
                *(void **)(obj + 0xC0) = arg0;
                if (arg0 != NULL) {
                    *(s32 *)(obj + 0xC4) = *(s32 *)arg0;
                }
                set_b7(obj);
                *(u16 *)(obj + 0x6) = *(u16 *)(obj + 0x6) & 0xFFFE;
                *(f32 *)(obj + 0x180) = lbl_13_rodata_714;
                *(u8 *)(obj + 0x16E) = 0;
                *(u8 *)(obj + 0x168) = 1;
                *(u8 *)(obj + 0x16F) = 1;
                *(u8 *)(obj + 0x169) = 1;
                *(u8 *)(obj + 0x170) = 2;
                *(u8 *)(obj + 0x16A) = 1;
                *(u8 *)(obj + 0x171) = 3;
                *(u8 *)(obj + 0x16B) = 1;
                *(u8 *)(obj + 0x172) = 4;
                *(u8 *)(obj + 0x16C) = 1;
                *(u8 *)(obj + 0x173) = 5;
                *(u8 *)(obj + 0x16D) = 1;
                *(u8 *)(obj + 0x174) = 6;
                *(u8 *)(obj + 0x16E) = 1;
                *(u8 *)(obj + 0x175) = 7;
                *(u8 *)(obj + 0x16F) = 1;
                *(u8 *)(obj + 0x176) = 8;
                *(u8 *)(obj + 0x170) = 1;
                *(s16 *)(obj + 0x1B6) = 1;
                fn_8015D1C4();
                fn_8015D25C(obj + 0x40);
            }
            break;
        case 9:
            obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (obj != NULL) {
                fn_8002010C(obj, 1, 0);
                *(void **)(obj + 0x20) = (void *)fn_13_79E0;
                *(void **)(obj + 0xC0) = arg0;
                if (arg0 != NULL) {
                    *(s32 *)(obj + 0xC4) = *(s32 *)arg0;
                }
                set_b7(obj);
                k = 0;
                *(u16 *)(obj + 0x6) = *(u16 *)(obj + 0x6) & 0xFFFE;
                *(f32 *)(obj + 0x180) = lbl_13_rodata_714;
                *(u8 *)(obj + 0x16E) = 0;
                *(u8 *)(obj + 0x168) = 0;
                *(u8 *)(obj + 0x16F) = 1;
                *(u8 *)(obj + 0x169) = 0;
                *(u8 *)(obj + 0x170) = 2;
                *(u8 *)(obj + 0x16A) = 0;
                *(u8 *)(obj + 0x171) = 3;
                *(u8 *)(obj + 0x16B) = 0;
                *(u8 *)(obj + 0x172) = 4;
                *(u8 *)(obj + 0x16C) = 0;
                *(u8 *)(obj + 0x173) = 5;
                *(u8 *)(obj + 0x16D) = 0;
                do {
                    i = fn_800203E4(5);
                    j = fn_800203E4(5);
                    sv = *(u8 *)(obj + 0x16E + i);
                    v = *(u8 *)(obj + 0x16E + j);
                    k++;
                    *(u8 *)(obj + 0x16E + i) = v;
                    *(s8 *)(obj + 0x16E + j) = sv;
                } while (k < 0x14);
                *(s16 *)(obj + 0x1B6) = 0;
                fn_8015D1C4();
                fn_8015D25C(obj + 0x40);
            }
            break;
        case 3:
            obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (obj != NULL) {
                *(void **)(obj + 0x20) = (void *)fn_13_57FC;
                *(void **)(obj + 0x38) = arg0;
                if (arg0 != NULL) {
                    *(s32 *)(obj + 0x3C) = *(s32 *)arg0;
                }
                *(void **)(obj + 0x4C) = (void *)lbl_13_rodata_4F8;
                obj2 = fn_8003D1D4(lbl_802B2900, *(void **)(arg0 + 0x250), -1, 0x400);
                if (obj2 != NULL) {
                    fn_8002010C(obj2, 1, 0);
                    *(void **)(obj2 + 0x20) = (void *)fn_13_5258;
                    *(u16 *)(obj2 + 0x6) = *(u16 *)(obj2 + 0x6) & 0xFFFE;
                    set_b7(obj2);
                    *(f32 *)(obj2 + 0x80) = lbl_13_rodata_6A8;
                    *(f32 *)(obj2 + 0x88) = lbl_13_rodata_6AC;
                    *(void **)(obj2 + 0xC8) = arg0;
                    if (arg0 != NULL) {
                        *(s32 *)(obj2 + 0xCC) = *(s32 *)arg0;
                    }
                    *(f32 *)(obj2 + 0xD0) = lbl_13_rodata_6B0;
                }
            }
            break;
        case 7:
            obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (obj != NULL) {
                *(void **)(obj + 0x20) = (void *)fn_13_57FC;
                *(void **)(obj + 0x38) = arg0;
                if (arg0 != NULL) {
                    *(s32 *)(obj + 0x3C) = *(s32 *)arg0;
                }
                *(void **)(obj + 0x4C) = (void *)(lbl_13_rodata_4F8 + 0x14);
                obj2 = fn_8003D1D4(lbl_802B2900, *(void **)(arg0 + 0x250), -1, 0x400);
                if (obj2 != NULL) {
                    fn_8002010C(obj2, 1, 0);
                    *(void **)(obj2 + 0x20) = (void *)fn_13_5258;
                    *(u16 *)(obj2 + 0x6) = *(u16 *)(obj2 + 0x6) & 0xFFFE;
                    set_b7(obj2);
                    *(f32 *)(obj2 + 0x80) = lbl_13_rodata_6A8;
                    *(f32 *)(obj2 + 0x88) = lbl_13_rodata_6AC;
                    *(void **)(obj2 + 0xC8) = arg0;
                    if (arg0 != NULL) {
                        *(s32 *)(obj2 + 0xCC) = *(s32 *)arg0;
                    }
                    *(f32 *)(obj2 + 0xD0) = lbl_13_rodata_6B0;
                }
            }
            break;
        case 8:
            obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (obj != NULL) {
                *(void **)(obj + 0x20) = (void *)fn_13_57FC;
                *(void **)(obj + 0x38) = arg0;
                if (arg0 != NULL) {
                    *(s32 *)(obj + 0x3C) = *(s32 *)arg0;
                }
                *(void **)(obj + 0x4C) = (void *)(lbl_13_rodata_4F8 + 0x28);
                obj2 = fn_8003D1D4(lbl_802B2900, *(void **)(arg0 + 0x250), -1, 0x400);
                if (obj2 != NULL) {
                    fn_8002010C(obj2, 1, 0);
                    *(void **)(obj2 + 0x20) = (void *)fn_13_5258;
                    *(u16 *)(obj2 + 0x6) = *(u16 *)(obj2 + 0x6) & 0xFFFE;
                    set_b7(obj2);
                    *(f32 *)(obj2 + 0x80) = lbl_13_rodata_6A8;
                    *(f32 *)(obj2 + 0x88) = lbl_13_rodata_6AC;
                    *(void **)(obj2 + 0xC8) = arg0;
                    if (arg0 != NULL) {
                        *(s32 *)(obj2 + 0xCC) = *(s32 *)arg0;
                    }
                    *(f32 *)(obj2 + 0xD0) = lbl_13_rodata_6B0;
                }
            }
            break;
        case 10:
            *(u8 *)(arg0 + 0x224) = 1;
            break;
        }
    *(s16 *)(arg0 + 0x21E) = *(s16 *)(arg0 + 0x21E) + 1;
}
