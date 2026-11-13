#include "types.h"

struct G {
    u8 pad[8];
    u8 *base;
};

struct Row {
    u8 pad[0x28];
    f32 f;
    u8 pad2[4];
};

struct P {
    s16 a;
    s16 b;
};

extern u32 lbl_80385DCC;
extern void *lbl_80385DD0;
extern s32 lbl_80385DE4;
extern void (*lbl_80385E40)(void);
extern s16 lbl_80385E6C;
extern s16 lbl_80385E6E;
extern f32 lbl_80385E70;
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;
extern struct P lbl_80385E7C;
extern s16 lbl_80385E80;
extern f32 lbl_80385E84;
extern f32 lbl_80385E88;
extern f32 lbl_80385E8C;
extern f32 lbl_80385E90;
extern f32 lbl_80385E94;
extern f32 lbl_80387F50;
extern u32 fn_8006F414(u32, u32, u32, f32);
extern void fn_8006DD2C(void);

void fn_8006DBB0(u32 arg0, s16 arg1, s16 arg2, s16 arg3, f32 f0, f32 f1, f32 f2) {
    struct Row *row;
    f32 inv;

    if (lbl_80385DD0 == 0) { return; }
    row = (struct Row *) ((struct G *) lbl_80385DD0)->base + arg0;
    inv = 0.0f;
    if (f0 <= inv) { return; }
    lbl_80385E7C.a = arg2;
    lbl_80385E7C.b = arg3;
    *((s32 *) &lbl_80385E80) = arg1;
    lbl_80385E8C = f0;
    lbl_80385E88 = __fres(f0);
    lbl_80385E90 = row->f;
    if (lbl_80385E90 > 0.0f) { inv = __fres(lbl_80385E90); }
    lbl_80385E94 = inv;
    {
        f32 t = lbl_80387F50 * (f32) (u32) lbl_80385DE4 * lbl_80385E88;
        s32 n = (s32) t;
        f32 frac = t - (f32) n;
        if (frac < 0.0f) { frac += 1.0f; }
        lbl_80385E84 = frac;
    }
    if (f1 > 0.0f) {
        lbl_80385E74 = f2;
        lbl_80385E78 = f2;
        lbl_80385E6E = 0;
        lbl_80385E6C = (s16) ((f32) lbl_80385DE4 * __fres(f1));
    } else {
        lbl_80385E74 = 0.0f;
        lbl_80385E6C = 0;
        lbl_80385E78 = 0.0f;
        lbl_80385E6E = 0;
    }
    lbl_80385E70 = 0.0f;
    lbl_80385E40 = fn_8006DD2C;
    fn_8006F414(lbl_80385DCC, arg0, 0, 1.0f);
}
