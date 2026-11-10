#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VEC;

extern u8 *lbl_80385B10;
extern const f32 lbl_80389BE4;
extern const f32 lbl_80389C10;
extern const f32 lbl_80389C38;
extern const f32 lbl_80389C3C;
extern const f32 lbl_80389C40;
extern const f32 lbl_80389C44;

extern void fn_8015E8A8(VEC *, void *, void *);
extern f32 fn_8015ECE4(void *);
extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);

f32 fn_800FB058(s32 arg0, f32 farg0) {
    VEC v __attribute__((aligned(16)));
    f32 r;
    f32 c;
    f32 d;
    s32 n;

    c = M2C_FIELD(lbl_80385B10, f32 *, 0x5C);
    fn_8015E8A8(&v, (void *) arg0, lbl_80385B10 + 0x40);
    d = fn_8015ECE4(&v);
    if (lbl_80389BE4 == c) {
        c = lbl_80389C38;
    }
    n = (s32) ((c * lbl_80389C10) * lbl_80389C3C / lbl_80389C40);
    c = fn_8015EFD0(n);
    r = lbl_80389C44 / (fn_8015F068(n) / c);
    return r * farg0 / d;
}
