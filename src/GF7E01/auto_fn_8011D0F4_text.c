#include "types.h"

extern void *memcpy(void *dst, const void *src, unsigned long n); /* extern */
__declspec(section ".data") extern u8 lbl_8021D1E0[];
__declspec(section ".data") extern f32 lbl_80223460[];
__declspec(section ".data") extern u8 lbl_8025FABC[];
__declspec(section ".data") extern u8 lbl_8025FB34[];
__declspec(section ".data") extern u8 lbl_802B2900[];
extern f32 lbl_8038A6D8;
extern const f32 lbl_8038A6E0;

extern void *fn_8003D1D4(void *, u32, s32, u32);
extern void fn_8002010C(void *, u32, u32);
extern void *fn_8015FFD4(s32);
extern void *fn_8003CFD0(void *, void *);
extern void fn_8015E8DC(f32 *, f32 *, f32);
extern void fn_80014E84(u32, u32, u32, u32);
extern u32 fn_80067D2C(u32, u32, u32, u32, u32);

extern u32 fn_80121664(void *);
extern u32 fn_8011D944(s32);
extern void fn_8011D9D0(void *);
extern u32 fn_8011D4B8(u32);

void *fn_8011D0F4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    void *obj;
    u8 *tbl;
    u8 *entry;
    void *alloc;
    s32 count;
    s32 __attribute__((aligned(16))) i;
    s32 __attribute__((aligned(16))) j;
    s16 sp8;
    s16 spA;
    s16 spC;
    f32 f28;
    f32 f29;
    f32 f30;
    f32 f31;
    f32 fmag;
    u8 *p;
    u8 *q;
    u8 *base;

    obj = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x150);
    if (obj == 0) {
        return obj;
    }

    fn_8002010C(obj, 1U, 0U);
    M2C_FIELD(obj, void **, 0x20) = (void *)fn_8011D4B8;
    M2C_FIELD(obj, void **, 0x2C) = (void *)fn_8011D9D0;
    M2C_FIELD(obj, void **, 0x24) = (void *)fn_8011D944;
    M2C_FIELD(obj, void **, 0x28) = (void *)fn_80121664;
    M2C_FIELD(obj, u16 *, 0x6) = (u16)(M2C_FIELD(obj, u16 *, 0x6) | 1);
    M2C_FIELD(obj, u8 *, 0xC4) = 5;
    count = (s8)M2C_FIELD(obj, u8 *, 0xC4);
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    alloc = fn_8015FFD4(count * 0xC0);
    if (alloc == 0) {
        alloc = 0;
    } else {
        f29 = lbl_80223460[0];
        f28 = lbl_8038A6D8;
        f30 = lbl_80223460[1];
        f31 = lbl_80223460[2];
        entry = (u8 *)alloc;
        for (i = 0; i < count; i++) {
            memcpy(entry, obj, 0x38);
            M2C_FIELD(entry, s32 *, 0x34) = -1;
            M2C_FIELD(entry, f32 *, 0x80) = f28;
            M2C_FIELD(entry, f32 *, 0x84) = f28;
            M2C_FIELD(entry, f32 *, 0x88) = f28;
            M2C_FIELD(entry, s32 *, 0x90) = 0;
            M2C_FIELD(entry, s32 *, 0x94) = 0;
            M2C_FIELD(entry, s32 *, 0x98) = 0;
            memcpy(entry + 0x40, lbl_8021D1E0, 0x40);
            M2C_FIELD(entry, f32 *, 0x9C) = f29;
            M2C_FIELD(entry, f32 *, 0xA0) = f30;
            M2C_FIELD(entry, f32 *, 0xA4) = f31;
            M2C_FIELD(entry, s32 *, 0xA8) = 0;
            M2C_FIELD(entry, u8 *, 0xAC) = 0;
            M2C_FIELD(entry, u16 *, 0xB0) = 0;
            entry += 0xC0;
        }
    }

    M2C_FIELD(obj, void **, 0xC0) = alloc;
    if (M2C_FIELD(obj, void **, 0xC0) == 0) {
        return fn_8003CFD0(&lbl_802B2900, obj);
    }

    M2C_FIELD(obj, u32 *, 0xD0) = arg0;
    M2C_FIELD(obj, void **, 0xD4) = M2C_FIELD((u8 *)arg0, void **, 0x0);
    M2C_FIELD(obj, u8 *, 0xF1) = (u8)arg3;

    tbl = lbl_8025FABC;
    p = (u8 *)M2C_FIELD(obj, void **, 0xC0);
    for (j = 0; j < 5; j++, tbl += 0x18, p += 0xC0) {
        if (M2C_FIELD(tbl, s16 *, 0x14) != 0) {
            f32 *pos = (f32 *)(p + 0x80);
            M2C_FIELD(p, f32 *, 0x80) = M2C_FIELD(tbl, f32 *, 0x8);
            M2C_FIELD(p, f32 *, 0x84) = M2C_FIELD(tbl, f32 *, 0xC);
            M2C_FIELD(p, f32 *, 0x88) = M2C_FIELD(tbl, f32 *, 0x10);
            fn_8015E8DC(pos, pos, lbl_8038A6E0);
            M2C_FIELD(p, u8 *, 0xB0) = (u8)(M2C_FIELD(p, u8 *, 0xB0) | 0x80);
        } else {
            M2C_FIELD(p, f32 *, 0x80) = M2C_FIELD((u8 *)arg1, f32 *, 0x0);
            M2C_FIELD(p, f32 *, 0x84) = M2C_FIELD((u8 *)arg1, f32 *, 0x4);
            M2C_FIELD(p, f32 *, 0x88) = M2C_FIELD((u8 *)arg1, f32 *, 0x8);
            M2C_FIELD(p, s32 *, 0x90) = M2C_FIELD((u8 *)arg2, s32 *, 0x0);
            M2C_FIELD(p, s32 *, 0x94) = M2C_FIELD((u8 *)arg2, s32 *, 0x4);
            M2C_FIELD(p, s32 *, 0x98) = M2C_FIELD((u8 *)arg2, s32 *, 0x8);
        }
        sp8 = (s16)M2C_FIELD(p, s32 *, 0x90);
        spA = (s16)M2C_FIELD(p, s32 *, 0x94);
        spC = (s16)M2C_FIELD(p, s32 *, 0x98);
        fn_80014E84((u32)(p + 0x40), (u32)&sp8, (u32)M2C_FIELD(p, u8 *, 0xAC), (u32)(p + 0x80));
        M2C_FIELD(p, u32 *, 0x34) = fn_80067D2C(M2C_FIELD(tbl, u32 *, 0x4), (u32)p, 0U, (u32)(p + 0x40), 0x20FEU);
        M2C_FIELD(p, s32 *, 0xA8) = M2C_FIELD(tbl, s32 *, 0x0);
    }

    M2C_FIELD(obj, s8 *, 0xED) = 0;
    base = &lbl_8025FB34[(M2C_FIELD(obj, u8 *, 0xF1) % 6) * 0x34];
    q = (u8 *)alloc + 0xC0;
    p = (u8 *)obj + 4;
    fmag = lbl_8038A6D8;
    j = 1;
    for (i = 0; i < 2; i++) {
        M2C_FIELD(p, f32 *, 0xD8) = fmag;
        switch (j) {
        case 1:
            M2C_FIELD(q, f32 *, 0x84) = M2C_FIELD(base, f32 *, 0x4);
            break;
        case 2:
            M2C_FIELD(q, s32 *, 0x94) = M2C_FIELD(base, s32 *, 0x14);
            break;
        case 3:
            M2C_FIELD(q, s32 *, 0x98) = M2C_FIELD(base, s32 *, 0x24);
            break;
        }
        j++;
        M2C_FIELD(p, f32 *, 0xDC) = fmag;
        switch (j) {
        case 1:
            M2C_FIELD(q, f32 *, 0x144) = M2C_FIELD(base, f32 *, 0x4);
            break;
        case 2:
            M2C_FIELD(q, s32 *, 0x154) = M2C_FIELD(base, s32 *, 0x14);
            break;
        case 3:
            M2C_FIELD(q, s32 *, 0x158) = M2C_FIELD(base, s32 *, 0x24);
            break;
        }
        j++;
        p += 8;
        q += 0x180;
    }

    return obj;
}
