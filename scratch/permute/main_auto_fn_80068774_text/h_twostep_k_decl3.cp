#include "types.h"

extern s32 lbl_80385DE4;
extern s8 lbl_80385E11;

extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern f32 lbl_80387DF0;
extern const f32 lbl_80387DF4;
extern const f32 lbl_80387DF8;
extern const f32 lbl_80387DFC;
extern const f32 lbl_80387E00;

f32 fn_8015EFD0(s32);
f32 fn_8015F068(s32);

f32 fn_80068774(s32 a, s32 b, s32 c, s32 d) {
    s32 v;
    f32 r;
    f32 acc;
    f32 tmp;
    s32 w;
    s32 u;

    v = lbl_80385DE4 >> b;
    v += c;

    switch (a) {
    case 0:
        r = lbl_80387DE8;
        break;
    case 1:
        r = fn_8015F068(v);
        if (r < lbl_80387DEC) {
            r = lbl_80387DEC;
        }
        break;
    case 2:
        r = fn_8015F068(v);
        r = lbl_80387DF0 * r + lbl_80387DF0;
        break;
    case 3:
        r = fn_8015F068(v) + lbl_80387DE8;
        if (r > lbl_80387DE8) {
            r = lbl_80387DE8;
        }
        break;
    case 4:
        v += d << 12;
        acc = lbl_80387DFC * fn_8015F068(v) + lbl_80387DF8;
        acc = lbl_80387E00 * fn_8015EFD0(v * 4 + 0x700) + acc;
        acc = acc - lbl_80387DF4 * fn_8015F068(v * 7 + 0x1600);
        { f32 t = fn_8015F068(v * 13 + 0xA500); f32 c = lbl_80387DF4; f32 p = c * t; r = p + acc; }
        if (r > lbl_80387DE8) {
            r = lbl_80387DE8;
        }
        if (r < lbl_80387DEC) {
            r = lbl_80387DEC;
        }
        break;
    case 5:
        if (lbl_80385E11 != 0) {
            w = (d << 12) & 0xE000;
            u = v + w;
        } else {
            w = (d << 12) & 0xE000;
            u = v - w;
        }
        u = (u16)u;
        if (u < 0x8000) {
            r = fn_8015EFD0(u * 2);
            r = lbl_80387DF0 - lbl_80387DF0 * r;
        } else {
            r = lbl_80387DEC;
        }
        break;
    }
    return r;
}
