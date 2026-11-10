#include "types.h"

typedef struct {
    u8 pad_000[0x2C];
    f32 f_02C;
    u8 pad_030[0x10];
    f32 arr_040[4];
} T1;

typedef struct {
    u8 pad_000[0x14];
    s16 h_014;
    u8 pad_016[0xA6];
} T2;

extern T1 *lbl_80385DD0;
extern s32 lbl_80385194;
extern f32 lbl_80385B00;
extern f32 lbl_80385DE0;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DFC;
extern f32 lbl_80387E14;
extern f32 lbl_80387E28;
extern const f64 lbl_80387E30;
extern const f64 lbl_80387E38;
extern T2 lbl_8029B2F0[];
extern f64 __fabs(f64);
extern f32 __fres(f32);
extern f32 fn_8015F068(s32);

f32 fn_80068B94(s32 arg0) {
    f32 v;
    f32 r;
    f32 d;
    s32 i;

    v = lbl_80385DD0->f_02C;
    if (arg0 >= 0 && arg0 < 4) {
        i = lbl_80385194 - 1;
    } else {
        i = 0;
    }
    d = lbl_80385B00 - lbl_80387DE8;
    v = v * lbl_80385DD0->arr_040[i & 3];
    v = v * (lbl_80387E28 * d + lbl_80387DE8);
    v = v * lbl_80385DE0;
    r = __fres((f32)(lbl_80387E38 * __fabs(fn_8015F068(lbl_8029B2F0[arg0].h_014 >> 1)) + lbl_80387E30));
    v = v * (r * (lbl_80387E14 * fn_8015F068(0xE38) + lbl_80387DFC));
    return v;
}
