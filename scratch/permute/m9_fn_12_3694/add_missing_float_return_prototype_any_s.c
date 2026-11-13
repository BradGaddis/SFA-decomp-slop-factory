#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_240;
extern const f32 lbl_12_rodata_254;
extern const f32 lbl_12_rodata_25C;
extern const f64 lbl_12_rodata_2C0;

extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_801239BC(void);
extern void fn_12_3924(void);
extern void fn_12_38D8(void);
extern void fn_12_3DC8(void);
extern void fn_12_38D4(void);
extern void *fn_80123238(void *, void *);
extern void fn_8001F4C0(void *, s32);
extern void *fn_12_4970(void *, s32, s32);
extern void *fn_12_3F10(void *);
extern void *fn_12_4328(void *, s32);
extern void fn_8003CFD0(void *, void *);

void *fn_12_3694(s32 arg0, u8 *arg1) {
    u8 *p;
    u8 *q;
    s32 j;
    s32 i;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x310);
    if (p != 0) {
        fn_8002010C(p, 4, 0x79);
        *(u16 *) (p + 0xC8) = 0xC100U;
        *(u32 *) (p + 0xC4) = (u32) fn_801239BC;
        *(u32 *) (p + 0x20) = (u32) fn_12_3924;
        *(u32 *) (p + 0x24) = (u32) fn_12_38D8;
        *(u32 *) (p + 0x2C) = (u32) fn_12_3DC8;
        *(u32 *) (p + 0x28) = (u32) fn_12_38D4;
        if (fn_80123238(p, arg1) != 0) {
            *(u16 *) (p + 0x100) |= 0x1000;
            *(f32 *) (p + 0x184) = lbl_12_rodata_240;
            *(u32 *) (p + 0xA8) = 0x16B2;
            *(f32 *) (p + 0xF0) = lbl_12_rodata_254;
            fn_8001F4C0(p, 0x640);
            *(u16 *) (p + 0xE4) = 4;
            *(f32 *) (p + 0x180) = lbl_12_rodata_25C * (f32) arg1[0x33];
            *(u8 *) (p + 0x1F1) = 0xF - (arg1[0x31] & 0xF) == 0;
            i = 0;
            j = 0;
            q = p;
            do {
                *(u32 *) (q + 0x2B0) =
                    (u32) fn_12_4970(p, i ? 4 : 0, i ? 0 : (s8) p[0x1F1]);
                if (*(u32 *) (q + 0x2B0) != 0) {
                    *(u32 *) (q + 0x2B4) =
                        *(u32 *) *(u32 *) (q + 0x2B0);
                }
                i++;
                j++;
                q += 8;
            } while (i < 2);
            q = p + (j << 3);
            *(u32 *) (q + 0x2B0) = (u32) fn_12_3F10(p);
            if (*(u32 *) (q + 0x2B0) != 0) {
                *(u32 *) (q + 0x2B4) = *(u32 *) *(u32 *) (q + 0x2B0);
            }
            j++;
            q = p + (j << 3);
            i = 0;
            do {
                *(u32 *) (q + 0x2B0) = (u32) fn_12_4328(p, i ? 4 : 0);
                if (*(u32 *) (q + 0x2B0) != 0) {
                    *(u32 *) (q + 0x2B4) =
                        *(u32 *) *(u32 *) (q + 0x2B0);
                }
                i++;
                q += 8;
            } while (i < 2);
        } else {
            fn_8003CFD0(lbl_802B2900, p);
        }
    }
    return p;
}
