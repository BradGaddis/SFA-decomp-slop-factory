#include "types.h"

typedef struct {
    f32 m[12];
} Blk;

extern Blk lbl_8021524C;
extern f32 lbl_802D2B7C[16];
extern u8 lbl_80386244;
extern f32 lbl_80385B08;
extern f32 lbl_80386240;
extern const f32 lbl_80389814;
extern const f32 lbl_80389818;
extern const f32 lbl_8038981C;
extern const f32 lbl_80389820;
extern const f32 lbl_80389824;
extern const f32 lbl_80389828;

extern f64 fn_801FF69C(f32);
extern f32 fn_8015F068(s32);

void fn_800EC130(void) {
    Blk tmp = lbl_8021524C;
    f32 *base;
    s32 i;

    if (*(s8 *)&lbl_80386244 == 0) {
        lbl_80386244 = 1;
        lbl_80386240 = lbl_80389814;
    }
    lbl_80386240 += lbl_80385B08;
    base = lbl_802D2B7C;
    for (i = 0; i < 12; i += 3) {
        f32 t = lbl_80386240;
        f32 f = tmp.m[i / 3];
        f32 r = (f32)fn_801FF69C(t / f);
        r = lbl_80389820 * (lbl_80386240 - f * r) / f;
        r = lbl_80389818 * ((lbl_8038981C + fn_8015F068((s32)r)) * lbl_80389818);
        base[i] = r;
    }
    lbl_802D2B7C[12] = lbl_802D2B7C[0];
    {
        volatile f32 *v = base;
        f32 lo;
        f32 hi;
        lo = v[0]; hi = v[3]; v[1] = lbl_80389824 * (hi - lo) + lo;
        lo = v[0]; hi = v[3]; v[2] = lbl_80389828 * (hi - lo) + lo;
        lo = v[3]; hi = v[6]; v[4] = lbl_80389824 * (hi - lo) + lo;
        lo = v[3]; hi = v[6]; v[5] = lbl_80389828 * (hi - lo) + lo;
        lo = v[6]; hi = v[9]; v[7] = lbl_80389824 * (hi - lo) + lo;
        lo = v[6]; hi = v[9]; v[8] = lbl_80389828 * (hi - lo) + lo;
        lo = v[9]; hi = v[12]; v[10] = lbl_80389824 * (hi - lo) + lo;
        lo = v[9]; hi = v[12]; v[11] = lbl_80389828 * (hi - lo) + lo;
    }
}
