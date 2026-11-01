#include "types.h"

typedef struct { f32 x, y, z; } Vec;

extern const f32 lbl_80387CE8;
extern __declspec(section ".data") u8 lbl_802B2900[];
extern u8 *fn_8003D1D4(u8 *pool, u32 id, s32 lo, u32 size);
extern u32 *fn_80022CFC(Vec *v, u8 flag);
extern void fn_8005E62C(void);

void fn_8005E564(u32 id, Vec *v, u32 flag) {
    u8 *p;
    s32 *r;

    if (v->z > lbl_80387CE8) {
        p = fn_8003D1D4(lbl_802B2900, id, -1, 0x58);
        if (p != 0) {
            *(void **)(p + 0x20) = (void *)fn_8005E62C;
            r = (s32 *)fn_80022CFC(v, (u8)flag);
            *(s32 **)(p + 0x38) = r;
            if (r != 0) {
                *(s32 *)(p + 0x3c) = *r;
            }
            *(f32 *)(p + 0x40) = v->x;
            *(f32 *)(p + 0x44) = v->y;
            *(f32 *)(p + 0x48) = v->z;
            *(f32 *)(p + 0x4c) = v->x;
            *(f32 *)(p + 0x50) = v->y;
            *(f32 *)(p + 0x54) = v->z;
        }
    }
}
