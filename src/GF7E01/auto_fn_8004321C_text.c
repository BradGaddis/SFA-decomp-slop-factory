#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s16 a, b, c;
} S8;

typedef struct {
    s32 x, y;
    f32 z;
} S10;

extern u32 lbl_80385B10;
extern u32 lbl_80385AE4;
extern u32 fn_80040EE0(void *self);
extern void fn_80040BC0(void *p, s32 z);
extern void fn_8004059C(void *p, s32 z);
extern void fn_8001295C(void *out, void *in, s32 n);
extern void fn_80012900(void *out, void *in, s32 n);
extern void fn_800131C4(void *out, void *in, void *m);
extern void fn_80040898(void *a, void *b, void *c, void *d);
extern void fn_8003C754(void *v, void *s);
extern void fn_80040028(void *self, s32 z);

void fn_8004321C(u8 *self)
{
    u8 buf2[0x24];
    u8 mat[0x24];
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    S10 s10;
    S8 s8;

    if (fn_80040EE0(self) == 0) {
        return;
    }
    fn_80040BC0(self + 0x110, 0);
    fn_8004059C(self + 0x17c, 0);
    s8.a = 0;
    s8.b = (s16)(*(u32 *)(*(u32 *)(self + 0x88) + 4) + 0x10000 - 0x8000);
    s8.c = 0;
    fn_8001295C(buf2, &s8, 4);
    fn_80012900(mat, &s8, 4);
    fn_800131C4(&v1, self + 0x2b8, mat);
    {
        u8 *pv = *(u8 **)(self + 0x84);
        v2.x = *(f32 *)(pv + 0);
        v2.y = *(f32 *)(pv + 4);
        v2.z = *(f32 *)(pv + 8);
    }
    fn_800131C4(&v2, &v2, mat);
    fn_80040898(&v2, &v1, &v2, self + 0x17c);
    fn_800131C4(self + 0x2b8, &v2, buf2);
    fn_800131C4(&v3, self + 0x110, buf2);
    *(f32 *)(self + 0x2c4) = *(f32 *)(self + 0x2b8) + v3.x;
    *(f32 *)(self + 0x2c8) = *(f32 *)(self + 0x2bc) + v3.y;
    *(f32 *)(self + 0x2cc) = *(f32 *)(self + 0x2c0) + v3.z;
    s10.x = s8.b + *(s32 *)(self + 0x11c);
    s10.y = *(s32 *)(*(u32 *)(self + 0x88)) + *(s32 *)(self + 0x120);
    s10.z = *(f32 *)(self + 0x124);
    fn_8003C754(&v3, &s10);
    *(f32 *)(self + 0x40) = *(f32 *)(self + 0x2c4) + v3.x;
    *(f32 *)(self + 0x44) = *(f32 *)(self + 0x2c8) + v3.y;
    *(f32 *)(self + 0x48) = *(f32 *)(self + 0x2cc) + v3.z;
    *(s32 *)(self + 0x50) = -s10.y;
    *(s32 *)(self + 0x54) = s10.x;
    *(u32 *)(self + 0x58) = *(u32 *)(*(u32 *)(self + 0x88) + 8);
    *(f32 *)(self + 0x5c) = *(f32 *)(self + 0x128);
    *(f32 *)(self + 0x60) = *(f32 *)(self + 0x12c);
    fn_80040028(self, 0);
}
