#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 w;
} Vec;

__declspec(section ".data") extern f32 lbl_4_rodata_130;
__declspec(section ".data") extern u8 *lbl_4_bss_270;

s32 fn_4_34C8(Vec * __restrict out, u32 * __restrict pw, s32 i) {
    Vec *self = out;
    f32 zero;
    s32 ret;
    u8 *p = (u8 *) lbl_4_bss_270;

    if (p == NULL || i < 0 || i >= *(s32 *) (p + 0x5C)) {
        zero = lbl_4_rodata_130;
        self->x = self->y = self->z = zero;
        *pw = 0;
        ret = -1;
    } else {
        Vec *v = (Vec *) (p + *(u32 *) (p + 0x2C));
        self->x = v[i].x;
        self->y = v[i].y;
        self->z = v[i].z;
        *pw = v[i].w;
        ret = 0;
    }
    return ret;
}
