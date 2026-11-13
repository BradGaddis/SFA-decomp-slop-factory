#include "types.h"

extern u8 *lbl_80386450;
extern f32 lbl_11_rodata_1480;
extern f32 lbl_11_rodata_1484;
extern f32 lbl_11_rodata_1488;
extern f32 lbl_11_rodata_1498;
extern void fn_11_35DFC(f32 *out, s32 arg);

s32 fn_11_3499C(u32 id, f32 *out, s32 *arg2)
{
    u8 *p;
    u8 *obj;
    u8 *q;
    u8 *e;
    u8 *t;
    s32 *offs;
    s32 i;
    s32 k;
    s16 m;
    f32 z;

    p = lbl_80386450;
    if (p == NULL) {
        return -1;
    }
    obj = NULL;
    if (*(u32 *)(p + 0x0) == id) {
        obj = *(u8 **)(p + 0x4);
    } else if (*(u32 *)(p + 0x18) == id) {
        obj = *(u8 **)(p + 0x1C);
    } else {
        q = p + 0x30;
        if (*(u32 *)(q + 0x0) == id) {
            obj = *(u8 **)(q + 0x4);
        } else if (*(u32 *)(q + 0x18) == id) {
            obj = *(u8 **)(q + 0x1C);
        } else if (*(u32 *)(q + 0x30) == id) {
            obj = *(u8 **)(q + 0x34);
        } else if (*(u32 *)(q + 0x48) == id) {
            obj = *(u8 **)(q + 0x4C);
        } else if (*(u32 *)(q + 0x60) == id) {
            obj = *(u8 **)(q + 0x64);
        } else if (*(u32 *)(q + 0x78) == id) {
            obj = *(u8 **)(q + 0x7C);
        }
    }
    if (obj == NULL) {
        return -1;
    }
    if (*(s32 *)(obj + 0x4) == 0) {
        return -1;
    }
    offs = (s32 *)(obj + *(s32 *)(obj + 0x8));
    i = 0;
    *(f32 *)((u8 *)lbl_80386450 + 0x1E0) = lbl_11_rodata_1480;
    *(f32 *)((u8 *)lbl_80386450 + 0x1E4) = lbl_11_rodata_1484;
    for (; i < *(s32 *)(obj + 0x4); i++) {
        e = obj + offs[i];
        m = *(s16 *)(e + 0x2);
        t = e + 0x20;
        for (k = 0; k < m; k++, t += 0x20) {
            if (*(s16 *)(t + 0x0) != 0xC) {
                continue;
            }
            fn_11_35DFC(out, *(s32 *)(t + 0x4));
            arg2[0] = 0;
            arg2[1] = (s32)((*(u8 *)(t + 0x8) << 0xD) & 0xE000);
            arg2[2] = 0;
            *(u8 *)((u8 *)lbl_80386450 + 0xC7) = 1;
            {
                f32 v0 = *(f32 *)(t + 0xC);
                if (!(v0 == lbl_11_rodata_1488)) {
                    *(f32 *)((u8 *)lbl_80386450 + 0x1E0) = v0;
                }
            }
            if (lbl_11_rodata_1488 != *(f32 *)(t + 0x10)) {
                *(f32 *)((u8 *)lbl_80386450 + 0x1E4) = *(f32 *)(t + 0x10);
            }
            return 1;
        }
    }
    z = lbl_11_rodata_1488;
    *(f32 *)((u8 *)out + 0x0) = z;
    *(f32 *)((u8 *)out + 0x4) = lbl_11_rodata_1498;
    *(f32 *)((u8 *)out + 0x8) = z;
    return -1;
}
