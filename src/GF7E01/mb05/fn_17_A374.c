/* mb05:fn_17_A374 - initialiser for entity slot `c` (0..1).
 *
 * Two flattened tables off lbl_17_data_0 are read by `c`:
 *   0x270: the slot's type word, passed to fn_8002010C(a, 4, type);
 *   0x278: the record index, clamped to < 0x13, then row = (0xE8 + idx*0x14).
 * `ofs` is deliberately re-derived before the second read: MWCC's global CSE
 * otherwise keeps `base + ofs` in the saved register and folds the table
 * constants into the load displacements, whereas retail keeps the byte offset
 * itself live and materialises each table base (addi/lwzx) per site.
 * The 0xB0 flag is a real 1-bit bitfield (rlwimi), not a byte OR.
 */
#include "types.h"

typedef struct S_fn_17_A374_bit {
    u8 top:1;
    u8 low:7;
} S_fn_17_A374_bit;

typedef struct S_fn_17_A374_row {
    s32 f0;
    s32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
} S_fn_17_A374_row;

typedef struct S_fn_17_A374_data {
    u8 pad[0x270];
    s32 t270[2];
    s32 t278[2];
    s32 pad2[4];
    u8 row[0x20];
} S_fn_17_A374_data;

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, u16);
extern s16 fn_80067D2C(s32, void *, s32, void *, s32);
extern void fn_17_A824(void);
extern void fn_17_A91C(void);
extern void fn_17_A960(void);
extern void fn_17_AA04(void);
extern void fn_17_ADA8(void);
extern void fn_17_ADFC(void);
extern void fn_17_B2F8(void);
extern void fn_17_B31C(void);
extern void fn_17_B360(void);
extern void fn_17_B548(void);
extern u8 lbl_17_data_0[];
extern u8 *lbl_17_bss_268;
extern f32 lbl_17_rodata_C0[];
extern f32 lbl_17_rodata_10C[];
extern f32 lbl_17_rodata_204[];
extern f32 lbl_17_rodata_208[];
extern f32 lbl_17_rodata_20C[];
extern f32 lbl_17_rodata_210[];
extern u8 lbl_802B2900[];

void fn_17_A374(u8 *a, s32 b, s32 c) {
    S_fn_17_A374_data *cfg = (S_fn_17_A374_data *)lbl_17_data_0;
    u8 *p;
    u8 *q;
    S_fn_17_A374_row *row;
    S_fn_17_A374_row *last;
    s32 v;
    s32 idx;
    s32 ofs;
    f32 z;

    a = fn_8003D1D4(lbl_802B2900, a, -1, 0x170);
    if (a != 0) {
        ofs = c << 2;
        fn_8002010C(a, 4, *(s32 *)((u8 *)cfg + 0x270 + ofs));
        if (c == 0) {
            fn_8001F4C0(a, (u16)*(s16 *)(lbl_17_bss_268 + 8));
            *(s16 *)(a + 0xE4) = *(s16 *)(lbl_17_bss_268 + 0xA);
        } else {
            fn_8001F4C0(a, (u16)*(s16 *)(lbl_17_bss_268 + 0x10));
            *(s16 *)(a + 0xE4) = *(s16 *)(lbl_17_bss_268 + 0x12);
        }
        *(void **)(a + 0xC4) = (void *)fn_17_A824;
        *(void **)(a + 0x20) = (void *)&fn_17_AA04;
        *(void **)(a + 0x24) = (void *)&fn_17_A960;
        *(void **)(a + 0x2C) = (void *)&fn_17_A91C;
        ofs = c * 4;
        idx = *(s32 *)((u8 *)cfg + 0x278 + ofs);
        if (idx < 0x13) {
            row = (S_fn_17_A374_row *)((u8 *)cfg + 0xE8 + idx * 0x14);
            v = row->f0;
            if (v >= 0) {
                *(s32 *)(a + 0xA8) = v;
            } else {
                *(s32 *)(a + 0xA8) = 0;
                *(void **)(a + 0x2C) = 0;
                *(u16 *)(a + 6) &= 0xFFFE;
            }
            *(f32 *)(a + 0x80) = row->f2;
            *(f32 *)(a + 0x84) = row->f3;
            *(f32 *)(a + 0x88) = row->f4;
            *(s32 *)(a + 0x98) = 0;
            *(s32 *)(a + 0x94) = 0;
            *(s32 *)(a + 0x90) = 0;
            ((S_fn_17_A374_bit *)(a + 0xB0))->top = 1;
            v = row->f1;
            if (v >= 0) {
                *(s16 *)(a + 0xDC) = fn_80067D2C(v, a, 0, a + 0x40, 0x1801);
                *(u16 *)(a + 0xC8) |= 0x2000;
                *(void **)(a + 0x28) = (void *)&fn_17_B548;
            }
            *(s8 *)(a + 0xCC) = 7;
        }
        *(s8 *)(a + 0xCC) = 0x1E;
        q = *(u8 **)(a + 0x10);
        q = *(u8 **)(q + 0x10);
        q = *(u8 **)(q + 0x10);
        *(u8 **)(a + 0x100) = q;
        *(s32 *)(a + 0x104) = *(s32 *)(*(u8 **)(a + 0x100) + 0xC8);
        *(s32 *)(a + 0x108) = 0;
        *(u8 **)(a + 0x10C) = (u8 *)b;
        p = fn_8003D1D4(lbl_802B2900, a, -1, 0x120);
        if (p != 0) {
            fn_8002010C(p, 1, 0);
            *(s32 *)(p + 0xA8) = 0;
            if (c == 0) {
                *(f32 *)(p + 0x80) = lbl_17_rodata_C0[0];
                *(f32 *)(p + 0x84) = lbl_17_rodata_204[0];
                *(f32 *)(p + 0x88) = lbl_17_rodata_208[0];
                *(u32 *)(p + 0x90) = 0x8000;
                *(s32 *)(p + 0x94) = 0;
                *(s32 *)(p + 0x98) = 0;
            } else {
                *(f32 *)(p + 0x80) = lbl_17_rodata_C0[0];
                *(f32 *)(p + 0x84) = lbl_17_rodata_20C[0];
                *(f32 *)(p + 0x88) = lbl_17_rodata_210[0];
                *(s32 *)(p + 0x90) = -0x4000;
                *(u32 *)(p + 0x94) = 0x8000;
                *(s32 *)(p + 0x98) = 0;
            }
            z = lbl_17_rodata_10C[0];
            *(f32 *)(p + 0xA4) = z;
            *(f32 *)(p + 0xA0) = z;
            *(f32 *)(p + 0x9C) = z;
            *(s8 *)(p + 0xAC) = 0;
            ((S_fn_17_A374_bit *)(p + 0xB0))->top = 1;
            q = *(u8 **)(p + 0x10);
            q = *(u8 **)(q + 0x10);
            q = *(u8 **)(q + 0x10);
            q = *(u8 **)(q + 0x10);
            *(u8 **)(p + 0x100) = q;
            *(s32 *)(p + 0x104) = *(s32 *)(*(u8 **)(p + 0x100) + 0xC8);
            *(s32 *)(p + 0x108) = 0;
            *(u8 **)(p + 0x10C) = (u8 *)b;
            *(s32 *)(p + 0x110) = c;
            *(f32 *)(p + 0x114) = lbl_17_rodata_C0[0];
            *(void **)(p + 0x20) = (void *)&fn_17_ADFC;
            *(void **)(p + 0x24) = (void *)&fn_17_ADA8;
        }
        if (c == 1) {
            p = fn_8003D1D4(lbl_802B2900, a, -1, 0x120);
            if (p != 0) {
                fn_8002010C(p, 4, 0x98);
                *(s16 *)(p + 0xE4) = 0;
                *(void **)(p + 0xC4) = (void *)fn_17_B2F8;
                *(void **)(p + 0x20) = (void *)&fn_17_B360;
                *(void **)(p + 0x2C) = (void *)&fn_17_B31C;
                last = (S_fn_17_A374_row *)((u8 *)cfg + 0xE8);
                v = *(s32 *)((u8 *)last + 0x168);
                if (v >= 0) {
                    *(s32 *)(p + 0xA8) = v;
                } else {
                    *(s32 *)(p + 0xA8) = 0;
                    *(void **)(p + 0x2C) = 0;
                    *(u16 *)(p + 6) &= 0xFFFE;
                }
                *(f32 *)(p + 0x80) = *(f32 *)((u8 *)last + 0x170);
                *(f32 *)(p + 0x84) = *(f32 *)((u8 *)last + 0x174);
                *(f32 *)(p + 0x88) = *(f32 *)((u8 *)last + 0x178);
                *(s32 *)(p + 0x98) = 0;
                *(s32 *)(p + 0x94) = 0;
                *(s32 *)(p + 0x90) = 0;
                ((S_fn_17_A374_bit *)(p + 0xB0))->top = 1;
                v = *(s32 *)((u8 *)last + 0x16C);
                if (v >= 0) {
                    *(s16 *)(p + 0xDC) = fn_80067D2C(v, p, 0, p + 0x40, 0x1801);
                    *(u16 *)(p + 0xC8) |= 0x2000;
                    *(void **)(p + 0x28) = (void *)&fn_17_B548;
                }
                *(s8 *)(p + 0xCC) = 7;
                *(s8 *)(p + 0xCC) = 0x1E;
                q = *(u8 **)(p + 0x10);
                q = *(u8 **)(q + 0x10);
                q = *(u8 **)(q + 0x10);
                q = *(u8 **)(q + 0x10);
                *(u8 **)(p + 0x100) = q;
                *(s32 *)(p + 0x104) = *(s32 *)(*(u8 **)(p + 0x100) + 0xC8);
                *(s32 *)(p + 0x108) = 0;
                *(u8 **)(p + 0x10C) = (u8 *)b;
            }
        }
        *(s32 *)(a + 0x110) = c;
        *(s32 *)(a + 0x114) = 0;
        *(s8 *)(a + 0x118) = 0;
        q = *(u8 **)(a + 0x100);
        q += b;
        *(s8 *)(q + 0x184) = (s8)c;
        q = *(u8 **)(a + 0x100);
        q += b;
        *(s8 *)(q + 0x190) = 0;
    }
}
