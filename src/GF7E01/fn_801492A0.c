#include "types.h"

extern void (*lbl_8038587C)(s32);
extern s32 fn_80148D18(u8 *self, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);

#define F(o) (*(f32 *)(self + (o)))
#define P(o) (*(s32 *)(self + (o)))

s32 fn_801492A0(u8 *self, f32 x, f32 y, f32 z, f32 w, f32 h, f32 r) {
    u8 i;

    if (x < 0.0f || x > 1.0f || y < 0.01f || y > 10.0f || z < 0.0f || z > 1.0f ||
        r < 0.0f || r > 1.0f || w < 0.0f || w > 1.0f || h < 0.0f || h > 0.1f) {
        return 0;
    }
    F(0x168) = x;
    F(0x19C) = z;
    F(0x1A8) = r;
    F(0x1A0) = w;
    if (F(0x1A0) < 0.05f) {
        F(0x1A0) = 0.05f;
    }
    F(0x1A0) = 1.0f - (0.05f + 0.8f * F(0x1A0));
    for (i = 0; i < 9; i++) {
        lbl_8038587C(*(s32 *)(self + i * 0x14 + 0x00C));
    }
    for (i = 0; i < 9; i++) {
        lbl_8038587C(*(s32 *)(self + i * 0x14 + 0x0C0));
    }
    if (*(s32 *)(self + 0x1A4) != 0) {
        for (i = 0; i < 3; i++) {
            lbl_8038587C(*(s32 *)(self + i * 4 + 0x1AC));
        }
    }
    return fn_80148D18(self, x, y, z, w, h, r);
}
