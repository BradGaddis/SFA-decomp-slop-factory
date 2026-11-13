#include "types.h"

typedef struct {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 x2;
    f32 y2;
    f32 z2;
    u8 unk20[12];
    f32 f;
    u8 *p;
} Out;

extern const f32 lbl_80387088;

void fn_8015E8A8(void *, void *, void *);
f32 fn_8015ECE4(void *);
f32 fn_8015E904(void *, void *);
s32 fn_800259EC(void *, void *, f32);
f32 fn_80061F84(void *, void *, void *, f32, f32, u32, u32);

u32 fn_80025624(u8 * __restrict arg0, u8 * __restrict arg1) {
    u8 *self = arg0;
    f32 v[3];
    Out out;
    f32 len;
    u32 res;
    u32 ret;

    fn_8015E8A8(v, self + 0x10, self + 4);
    len = fn_8015ECE4(v);
    res = fn_800259EC(self, arg1, fn_8015E904(v, v));
    if (res != 0) {
        len *= *(f32 *) (arg1 + 4);
    }
    if (fn_80061F84(self + 4, v, &out, *(f32 *) (self + 0x1C), len, *(u32 *) self, 0x2810) >= lbl_80387088) {
        res = (u32) out.p;
        *(u32 *) arg1 = res;
        *(f32 *) (arg1 + 8) = out.x2;
        *(f32 *) (arg1 + 0xC) = out.y2;
        *(f32 *) (arg1 + 0x10) = out.z2;
        *(f32 *) (arg1 + 0x14) = out.x1;
        *(f32 *) (arg1 + 0x18) = out.y1;
        *(f32 *) (arg1 + 0x1C) = out.z1;
        *(f32 *) (arg1 + 4) = (len - out.f) / len;
        *(s8 *) (arg1 + 0x20) = (s8) out.unk06;
        switch (res) {
        default:
            if (((u8 *) res)[5] & 2) {
                break;
            }
        case 0:
            res = 0xFFFFFFFF;
            break;
        }
    } else {
        switch (res) {
        default:
            break;
        case 0:
            res = 0;
            break;
        }
    }
    ret = res;
    if ((s32) res == -1) {
        ret = 0;
    }
    return ret;
}
