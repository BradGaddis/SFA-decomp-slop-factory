#include "types.h"

extern void *memcpy(void *, const void *, u32);
extern s32 fn_8015FFD4(s32);
extern void fn_80160030(u32);
extern void fn_800F587C(u8 *);
extern u32 fn_800F511C(void);

__declspec(section ".data") extern u8 lbl_802D3FE0[];
__declspec(section ".data") extern M2C_UNK lbl_802D4820;
extern s32 lbl_803862A8;
extern s32 lbl_803862AC;
extern s32 lbl_803862B0;
extern s32 lbl_803862B4;
extern s32 lbl_803862B8;
extern s32 lbl_803862BC;
extern s32 lbl_803862C0;
extern s32 lbl_803862C4;
extern s32 lbl_803862CC;

u32 fn_800F562C(u8 *p) {
    s32 i;
    s32 i2;
    s32 idx;
    s32 idx2;
    u8 *d;
    u8 *e;
    u8 *tbl;
    s32 kind;
    s32 id;
    u32 r;

    memcpy(&lbl_803862C4, p, 4);
    d = (u8 *) &lbl_802D4820;
    i = 0;
    p += 4;
    while (i < lbl_803862C4) {
        memcpy(d, p, 0xA0);
        p += 0xA0;
        d += 0xA0;
        i++;
    }
    memcpy(&lbl_803862B0, p, 4);
    p += 4;
    fn_80160030((u32) lbl_803862B8);
    lbl_803862B8 = fn_8015FFD4(lbl_803862B0 * 0x4C);
    idx2 = 0;
    i2 = 0;
    while (i2 < lbl_803862B0) {
        memcpy((u8 *) lbl_803862B8 + idx2, p, 0x4C);
        p += 0x4C;
        idx2 += 0x4C;
        i2++;
    }
    memcpy(&lbl_803862AC, p, 4);
    p += 4;
    lbl_803862A8 = lbl_803862AC + 9;
    fn_80160030((u32) lbl_803862B4);
    lbl_803862B4 = fn_8015FFD4(lbl_803862A8 * 4);
    {
        s32 i3;
        s32 idx3;
        idx3 = 0;
        i3 = 0;
        while (i3 < lbl_803862AC) {
            tbl = (u8 *) lbl_803862B4;
            memcpy(&id, p, 4);
            *((u32 *) (tbl + idx3)) = (u32) ((u8 *) lbl_803862B8 + id * 0x4C);
            p += (u32) (p + 4) - (u32) p;
            idx3 += 4;
            i3++;
        }
    }
    memcpy(&lbl_803862BC, p, 4);
    p += 4;
    fn_80160030((u32) lbl_803862C0);
    lbl_803862C0 = fn_8015FFD4(lbl_803862BC * 0xF0);
    {
        s32 i4;
        s32 idx4;
        idx4 = 0;
        i4 = 0;
        while (i4 < lbl_803862BC) {
            e = (u8 *) lbl_803862C0 + idx4;
            memcpy(e, p, 0xF0);
            *((u32 *) (e + 0x64)) = (u32) ((u8 *) &lbl_802D4820 + *((u32 *) (e + 0x64)) * 0xA0);
            idx4 += 0xF0;
            p += (u32) (p + 0xF0) - (u32) p;
            i4++;
        }
    }
    {
        s32 i5;
        s32 idx5;
        idx5 = 0;
        i5 = 0;
        lbl_803862CC = 0;
        while (i5 < lbl_803862BC) {
            fn_800F587C((u8 *) lbl_803862C0 + idx5);
            idx5 += 0xF0;
            i5++;
        }
    }
    r = (u32) memcpy(&kind, p, 4);
    if (kind == 0x2A6) {
        memcpy(lbl_802D3FE0, p + 4, kind * 2);
        return fn_800F511C();
    }
    return r;
}
