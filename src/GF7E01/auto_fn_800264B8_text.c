#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

extern f32 lbl_803870C8;
extern f32 lbl_803870CC;
extern f32 lbl_803870D0;
extern f32 lbl_803870D4;
extern f32 lbl_803870D8;
extern f32 lbl_803870DC;
extern f32 lbl_803870E0;
extern f32 lbl_80385B08;
extern u32 lbl_80385AE4;
extern u32 lbl_80385CD8;
extern Vec3 lbl_802A65B0;
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern void fn_8003CFD0(void *p, u8 *self);
extern f32 fn_8015F068(s32 k);
extern void fn_80025494(void *buf);
extern void fn_8015D1C4(void);
extern void fn_80020318(Vec3 *v);
extern void fn_8015D8DC(f32 a, f32 b, f32 c);
extern void fn_8015D25C(void *p);
extern void fn_800D27A8(void *p, f32 f);
extern void *memset(void *p, s32 c, u32 n);

void fn_800264B8(u8 *self)
{
    u8 buf[0x2c];
    u8 *g;
    f32 t;

    *(f32 *)(self + 0xc4) = *(f32 *)(self + 0xc4) + lbl_80385B08;
    if (*(f32 *)(self + 0xc4) >= lbl_803870CC) {
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }
    t = *(f32 *)(self + 0xc4);
    if (t <= lbl_803870C8) {
        *(f32 *)(self + 0xcc) =
            *(f32 *)(self + 0xd0) * fn_8015F068((s32)(lbl_803870D0 * t));
    } else {
        *(f32 *)(self + 0xcc) =
            *(f32 *)(self + 0xd0) -
            (t - lbl_803870C8) * (*(f32 *)(self + 0xd0) / lbl_803870D4);
    }
    if (*(f32 *)(self + 0xc4) > *(f32 *)(self + 0xc8)) {
        *(f32 *)(self + 0xc8) = *(f32 *)(self + 0xc8) + lbl_803870D8;
        if (*(f32 *)(self + 0xc8) > lbl_803870C8) {
            *(f32 *)(self + 0xc8) = lbl_803870DC;
        }
        memset(buf, 0, 0x2c);
        *(u32 *)(buf + 0x24) = 0xf70;
        *(u8 *)(buf + 0x20) = 1;
        g = lbl_802A2B60;
        *(f32 *)(buf + 0x4) = *(f32 *)(self + 0x80);
        *(f32 *)(buf + 0x8) = *(f32 *)(self + 0x84);
        *(f32 *)(buf + 0xc) = *(f32 *)(self + 0x88);
        *(f32 *)(buf + 0x10) = *(f32 *)(self + 0xcc);
        *(s16 *)(buf + 0x28) = (s16) * (u32 *)(self + 0xc0);
        *(u8 *)(buf + 0x2a) = (u8) * (u16 *)(self + 0xd4);
        if (*(u8 *)(g + 0x13d) == 0) {
            if (*(f32 *)(self + 0xc8) < lbl_803870E0) {
                lbl_802A65B0.x = *(f32 *)(self + 0x80);
                lbl_802A65B0.y = *(f32 *)(self + 0x84);
                lbl_802A65B0.z = *(f32 *)(self + 0x88);
                lbl_80385CD8 = lbl_80385AE4;
            }
        }
        fn_80025494(buf);
    }
    fn_8015D1C4();
    fn_80020318((Vec3 *)(self + 0x80));
    fn_8015D8DC(*(f32 *)(self + 0xcc), *(f32 *)(self + 0xcc),
                *(f32 *)(self + 0xcc));
    fn_8015D25C(self + 0x40);
    {
        u32 pair[2];

        pair[0] = *(u32 *)(self + 0xd8);
        pair[1] = *(u32 *)(self + 0xdc);
        fn_800D27A8(pair, *(f32 *)(self + 0xcc));
    }
}
