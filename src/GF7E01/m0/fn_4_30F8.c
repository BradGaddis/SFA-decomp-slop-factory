#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 w;
} Vec;

__declspec(section ".data") extern f32 lbl_4_rodata_130;
__declspec(section ".data") extern u8 *lbl_4_bss_270;

s32 fn_4_30F8(Vec *out, s32 i) {
    u8 *p;
    Vec *v;
    f32 zero;

    p = (u8 *)lbl_4_bss_270;
    if (p == NULL || i < 0 || i >= *(s32 *)(p + 0x60)) {
        zero = lbl_4_rodata_130;
        out->x = out->y = out->z = zero;
        return -1;
    }
    v = (Vec *)(p + *(u32 *)(p + 0x30));
    out->x = v[i].x;
    out->y = v[i].y;
    out->z = v[i].z;
    return 0;
}
