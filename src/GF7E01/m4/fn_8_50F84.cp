#include "types.h"

extern "C" f32 *fn_8_4E694(s32, u8 *);
extern "C" f32 *fn_8_4E378(s32, u8 *);

extern "C" void fn_8_50F84(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 sp28[6];
    f32 sp8[8];
    f32 *m;
    f32 *q;
    u8 *attr;
    u8 *obj;
    u8 *tbl;
    u8 *node;
    void *fnp;
    u32 idx;
    u8 *sel;

    if (*(u32 *) (arg0 + 0xF8) == 0) {
        return;
    }
    idx = *(u32 *) (arg1 + 8);
    attr = *(u8 **) (arg0 + 0x20);
    node = *(u8 **) attr + ((u32 *) *(u32 *) (attr + 0x20))[idx * 2 + 1];
    if ((sel = arg2) == NULL) {
        sel = arg1;
    }
    m = fn_8_4E694((s32) arg0, sel);
    sp28[0] = (*(f32 *) (arg0 + 0xBC) * m[0]) + (*(f32 *) (arg0 + 0xC0) * m[2]);
    sp28[1] = (*(f32 *) (arg0 + 0xBC) * m[1]) + (*(f32 *) (arg0 + 0xC0) * m[3]);
    sp28[4] = *(f32 *) (arg0 + 0xCC) + ((*(f32 *) (arg0 + 0xBC) * m[4]) + (*(f32 *) (arg0 + 0xC0) * m[5]));
    sp28[2] = (*(f32 *) (arg0 + 0xC4) * m[0]) + (*(f32 *) (arg0 + 0xC8) * m[2]);
    sp28[3] = (*(f32 *) (arg0 + 0xC4) * m[1]) + (*(f32 *) (arg0 + 0xC8) * m[3]);
    sp28[5] = *(f32 *) (arg0 + 0xD0) + ((*(f32 *) (arg0 + 0xC4) * m[4]) + (*(f32 *) (arg0 + 0xC8) * m[5]));
    q = fn_8_4E378((s32) arg0, sel);
    sp8[0] = *(f32 *) (arg0 + 0xD4) * q[0];
    sp8[4] = (*(f32 *) (arg0 + 0xE4) * q[0]) + q[4];
    sp8[1] = *(f32 *) (arg0 + 0xD8) * q[1];
    sp8[5] = (*(f32 *) (arg0 + 0xE8) * q[1]) + q[5];
    sp8[2] = *(f32 *) (arg0 + 0xDC) * q[2];
    sp8[6] = (*(f32 *) (arg0 + 0xEC) * q[2]) + q[6];
    sp8[3] = *(f32 *) (arg0 + 0xE0) * q[3];
    sp8[7] = (*(f32 *) (arg0 + 0xF0) * q[3]) + q[7];
    obj = *(u8 **) (arg0 + 0xF8);
    tbl = *(u8 **) (obj + 4);
    fnp = *(void **) (tbl + 0x28);
    ((void (*)(u8 *, u32, u8 *, u8 *, u8 *, f32 *, f32 *)) fnp)(obj, *(u32 *) (arg0 + 0xF4),
                                                                arg0, node, node + 0x1C, sp28, sp8);
}
