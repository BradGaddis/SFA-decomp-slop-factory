#include "types.h"

typedef struct {
    s16 a, b, c;
} Tmp;

typedef struct {
    f32 x, y, z;
} Vec3;

extern u8 *lbl_80385DD0;
extern s32 lbl_80385DE4;
extern u8 lbl_802BCFE0[];
extern u8 lbl_802B8C60[];
extern f32 lbl_80387DF0;
extern f32 lbl_80387EE4;
extern f32 lbl_80387F34;
extern f32 lbl_80387F38;
extern f32 lbl_80387F3C;
extern f32 fn_8015F068(s32 a);
extern f32 fn_8015EFD0(void);
extern void fn_800139B8(void *tbl, Tmp *t, s32 n, Vec3 *v);

void fn_8006D570(void)
{
    u8 *ctx;
    u8 *list;
    u8 *tbl;
    Tmp t;
    Vec3 v;
    s32 i;
    s32 ang;
    f32 vy;
    f32 c30;
    f32 c31;
    f32 c26;
    f32 c27;
    f32 c28;

    if (lbl_80385DD0 == 0) {
        return;
    }
    ctx = *(u8 **)(lbl_80385DD0 + 8);
    list = *(u8 **)(ctx + 0xa64);
    tbl = lbl_802B8C60 + *(s16 *)(lbl_802BCFE0 + 0x6e) * 0x30;
    if (list == 0) {
        return;
    }
    c30 = lbl_80387F34;
    c31 = lbl_80387F38;
    c26 = lbl_80387DF0;
    c27 = lbl_80387EE4;
    c28 = lbl_80387F3C;
    for (i = 0; i < *(s16 *)(ctx + 0xa62); i++) {
        v.x = *(f32 *)(list + 0);
        v.y = *(f32 *)(list + 4);
        v.z = *(f32 *)(list + 8);
        t.a = 0;
        t.b = 0;
        t.c = 0;
        ang = (s32)(c31 * v.x + c30 * v.z) +
              (lbl_80385DE4 >> 1);
        v.y = v.y + c27 * (c26 + fn_8015F068(ang));
        t.a = (s16)((f32)t.a + c28 * fn_8015F068(ang + 0x2000));
        t.c = (s16)((f32)t.c + c28 * fn_8015EFD0());
        fn_800139B8(tbl, &t, 2, &v);
        list += 0xc;
        tbl += 0x30;
    }
}
