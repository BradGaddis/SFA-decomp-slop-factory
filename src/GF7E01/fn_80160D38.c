#include "types.h"

typedef struct {
    u8 pad00[8];
    u8 field_8;
    u8 pad09;
    u16 field_A;
    u8 pad0C[4];
    f32 field_10[4];
    f32 field_20[32];
} Obj;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

extern Obj *fn_80169320(void);

s32 fn_80160D38(s32 arg0, s32 idx, Vec4 *src) {
    Obj *p;
    s32 ret;
    f32 *dst;

    if (src == 0) {
        return 0;
    }
    p = fn_80169320();
    if (p == 0) {
        return 0;
    }
    switch (p->field_8) {
    case 4:
        ret = p->field_A;
        dst = p->field_20;
        if (idx >= ret) {
            return 0;
        }
        if (idx == -1) {
            p->field_10[0] = src->x;
            p->field_10[1] = src->y;
            p->field_10[2] = src->z;
            p->field_10[3] = src->w;
        } else {
            dst += idx * 32;
            dst[0] = src->x;
            dst[1] = src->y;
            dst[2] = src->z;
            dst[3] = src->w;
        }
        break;
    }
    return ret;
}
