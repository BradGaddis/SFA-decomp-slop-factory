#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

extern s32 lbl_80385AFC;
extern volatile f32 lbl_80385B08;
extern const f32 lbl_8038775C;
extern f32 lbl_80387770;
extern f32 lbl_80387774;
extern f32 lbl_80387784;
extern f32 lbl_8038778C;
extern f32 fn_8003C92C(f32 lo, f32 hi);
extern f32 lbl_803877E0;
extern void fn_800D335C(void *out, s32 a, void *self, s32 id, Vec3 *pv,
                        s32 b, s32 c, s32 d);

void fn_8004A49C(u8 *self)
{
    Vec3 __attribute__((aligned(16))) v;
    u8 __attribute__((aligned(16))) tmp[8];
    s32 __attribute__((aligned(16))) i;

    s16 fv = (s16)(*(s16 *)(self + 0x1f2) + ((lbl_80385AFC * 16) >> 8));

    *(s16 *)(self + 0x1f2) = fv;
    if (*(s16 *)(self + 0x1f4) > 0) {
        if (fv > *(s16 *)(self + 0x1f4)) {
            fv = *(s16 *)(self + 0x1f4);
        }
        *(s16 *)(self + 0x1f2) = fv;
        *(s16 *)(self + 0x1f0) =
            (s16)(*(s16 *)(self + 0x1f0) +
                  ((*(s16 *)(self + 0x1f2) * lbl_80385AFC) >> 8));
    } else {
        if (fv > -*(s16 *)(self + 0x1f4)) {
            fv = (s16)(-*(s16 *)(self + 0x1f4));
        }
        *(s16 *)(self + 0x1f2) = fv;
        *(s16 *)(self + 0x1f0) =
            (s16)(*(s16 *)(self + 0x1f0) -
                  ((*(s16 *)(self + 0x1f2) * lbl_80385AFC) >> 8));
    }
    if (*(u8 *)(self + 0x10d) & 1) {
        *(f32 *)(self + 0x1ec) = *(f32 *)(self + 0x1ec) - lbl_80385B08;
        if (*(f32 *)(self + 0x1ec) < lbl_8038775C) {
            for (i = 0; i < 3; i++) {
                v.x = *(f32 *)(self + 0x80) + fn_8003C92C(lbl_803877E0, lbl_80387784);
                v.y = *(f32 *)(self + 0x84) + fn_8003C92C(lbl_803877E0, lbl_80387784);
                v.z = *(f32 *)(self + 0x88) + fn_8003C92C(lbl_8038778C, lbl_80387770);
                fn_800D335C(tmp, 0, self, 0x12a, &v, 0, 0, 1);
            }
            *(f32 *)(self + 0x1ec) = fn_8003C92C(lbl_8038778C, lbl_80387774);
        }
    }
}
