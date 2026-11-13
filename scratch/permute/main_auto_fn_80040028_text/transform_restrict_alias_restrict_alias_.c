#include "types.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct { s16 x, y, z; } S16V;

extern __declspec(section ".sdata2") const f32 lbl_80387544;
extern __declspec(section ".sdata2") const f32 lbl_80387540;
extern __declspec(section ".sdata2") const f32 lbl_803875A8;
extern __declspec(section ".sdata2") const f32 lbl_80385B08;

extern void fn_8001295C(void *, void *, u32);
extern void fn_800131C4(Vec *, Vec *, f32 *);
extern f32 fn_8015ECE4(Vec *);
extern void fn_8015E904(Vec *, Vec *);
extern void fn_8015E8DC(Vec *, Vec *, f32);
extern f32 fn_80061F84(Vec *, Vec *, u8 *, u32, u32, f32, f32);
extern f32 fn_8003C370(f32, f32, f32, f32, f32);
extern f32 fn_8003C180(f32, f32, f32, u32);

void fn_80040028(u8 * __restrict p, u8 * __restrict arg1) {
    u8 *self = p;
    Vec v58;
    Vec v4C;
    Vec v40;
    Vec v34;
    Vec sp28;
    Vec sp1C;
    Vec sp10;
    S16V a8;
    f32 m[8];
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 r;
    u32 r31;
    u32 r30;

    if (*(s32 *) (self + 0x90) == 0) {
        return;
    }

    switch (*(s32 *) (self + 0x94)) {
    case 1:
        a8.x = *(s16 *) (arg1 + 0);
        a8.y = *(s16 *) (arg1 + 2);
        a8.z = 0;
        fn_8001295C(m, &a8, 4);
        v58.x = lbl_80387544;
        v58.y = *(f32 *) (arg1 + 4);
        v58.z = lbl_803875A8;
        fn_800131C4(&v58, &v58, m);
        f31 = (*(Vec **) (self + 0x84))->x + v58.x;
        f30 = *(f32 *) (self + 0x98) + ((*(Vec **) (self + 0x84))->y + v58.y);
        f29 = (*(Vec **) (self + 0x84))->z + v58.z;
        v58.x = *(f32 *) (self + 0x40) - f31;
        v58.y = *(f32 *) (self + 0x44) - f30;
        v58.z = *(f32 *) (self + 0x48) - f29;
        f28 = fn_8015ECE4(&v58);
        r30 = 0;
        r31 = 0x80;
        break;
    case 2:
        f31 = (*(Vec **) (self + 0x84))->x;
        f30 = *(f32 *) (self + 0x98) + (*(Vec **) (self + 0x84))->y;
        f29 = (*(Vec **) (self + 0x84))->z;
        v4C.x = *(f32 *) (self + 0x40) - f31;
        v4C.y = *(f32 *) (self + 0x44) - f30;
        v4C.z = *(f32 *) (self + 0x48) - f29;
        f28 = fn_8015ECE4(&v4C);
        r30 = 0;
        r31 = 0x80;
        break;
    case 3:
        f31 = (*(Vec **) (self + 0x84))->x;
        f30 = *(f32 *) (self + 0x98) + (*(Vec **) (self + 0x84))->y;
        f29 = (*(Vec **) (self + 0x84))->z;
        v40.x = *(f32 *) (self + 0x40) - f31;
        v40.y = *(f32 *) (self + 0x44) - f30;
        v40.z = *(f32 *) (self + 0x48) - f29;
        f28 = fn_8015ECE4(&v40);
        r30 = *(u32 *) (self + 0x80);
        r31 = 0x80;
        break;
    case 4:
        f31 = (*(Vec **) (self + 0x84))->x;
        f30 = *(f32 *) (self + 0x98) + (*(Vec **) (self + 0x84))->y;
        f29 = (*(Vec **) (self + 0x84))->z;
        v34.x = *(f32 *) (self + 0x40) - f31;
        v34.y = *(f32 *) (self + 0x44) - f30;
        v34.z = *(f32 *) (self + 0x48) - f29;
        f28 = fn_8015ECE4(&v34);
        r30 = *(u32 *) (self + 0x80);
        r31 = 0x80;
        break;
    default:
        return;
    }

    f28 -= *(f32 *) (self + 0x9C);
    if (f28 <= lbl_80387544) {
        return;
    }
    if (*(f32 *) (self + 0xC8) < lbl_80387544) {
        *(f32 *) (self + 0xD0) = f28;
        *(f32 *) (self + 0xC8) = f28;
    }
    sp28.x = *(f32 *) (self + 0x40) - f31;
    sp28.y = *(f32 *) (self + 0x44) - f30;
    sp28.z = *(f32 *) (self + 0x48) - f29;
    fn_8015E904(&sp1C, &sp28);
    fn_8015E8DC(&sp28, &sp1C, f28);
    sp10.x = *(f32 *) (self + 0x40) - sp28.x;
    sp10.y = *(f32 *) (self + 0x44) - sp28.y;
    sp10.z = *(f32 *) (self + 0x48) - sp28.z;
    r = fn_80061F84(&sp10, &sp1C, self + 0xD8, r30, r31, *(f32 *) (self + 0xA4), f28 + *(f32 *) (self + 0xA0));

    if (r > lbl_80387544) {
        *(f32 *) (self + 0xD0) = (f28 - r > lbl_80387544) ? f28 - r : lbl_80387544;
        *(f32 *) (self + 0xD4) = lbl_80387544;
    } else {
        *(f32 *) (self + 0xD0) = f28;
        if (*(f32 *) (self + 0xBC) <= lbl_80385B08) {
            *(f32 *) (self + 0xD4) = lbl_80387540;
        } else {
            *(f32 *) (self + 0xD4) += lbl_80385B08 / *(f32 *) (self + 0xBC);
            if (*(f32 *) (self + 0xD4) > lbl_80387540) {
                *(f32 *) (self + 0xD4) = lbl_80387540;
            }
        }
    }

    if ((r > lbl_80387544) != 0) {
        if (*(f32 *) (self + 0xC8) > *(f32 *) (self + 0xD0)) {
            *(f32 *) (self + 0xC0) -= lbl_80385B08;
            if (*(f32 *) (self + 0xC0) < lbl_80387544) {
                *(f32 *) (self + 0xC8) -= fn_8003C370(lbl_80387544, f28, *(f32 *) (self + 0xA8),
                                                  *(f32 *) (self + 0xAC), *(f32 *) (self + 0xC8) - *(f32 *) (self + 0xD0));
            }
            *(f32 *) (self + 0xC4) = *(f32 *) (self + 0xB8);
        } else {
            *(f32 *) (self + 0xC4) -= lbl_80385B08;
            if (*(f32 *) (self + 0xC4) < lbl_80387544) {
                *(f32 *) (self + 0xC8) += fn_8003C370(lbl_80387544, f28, *(f32 *) (self + 0xB4),
                                                  *(f32 *) (self + 0xB4), *(f32 *) (self + 0xD0) - *(f32 *) (self + 0xC8));
            }
            *(f32 *) (self + 0xC0) = *(f32 *) (self + 0xB0);
        }
        *(f32 *) (self + 0xCC) = *(f32 *) (self + 0xC8);
    } else {
        *(f32 *) (self + 0xC8) = fn_8003C180(*(f32 *) (self + 0xCC), *(f32 *) (self + 0xD0), *(f32 *) (self + 0xD4), 2);
    }

    fn_8015E8DC(&sp28, &sp1C, *(f32 *) (self + 0xC8));
    *(f32 *) (self + 0x40) = sp10.x + sp28.x;
    *(f32 *) (self + 0x44) = sp10.y + sp28.y;
    *(f32 *) (self + 0x48) = sp10.z + sp28.z;
}
