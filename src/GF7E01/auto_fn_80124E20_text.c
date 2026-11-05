#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_8038A870;
extern const f32 lbl_8038A874;
extern const f64 lbl_8038A880;

void* fn_8003D1D4(void*, u32, s32, u32);
void fn_8002010C(void*, u32, u32);
void fn_80125028(void);
void fn_8003CFD0(void*, void*);
u32 fn_80108CD8(u32, u32);

void* fn_80124E20(u32 arg0, u8* arg1) {
    u8* p = (u8*)fn_8003D1D4(lbl_802B2900, arg0, -1, 0x120);
    u8 flag;

    if (p != NULL) {
        fn_8002010C(p, 4, 0x1A);

    switch (*(u16*)(arg1 + 2)) {
    case 0x34:
    default:
        p[0x110] = 0;
        break;
    case 0x35:
        p[0x110] = 1;
        break;
    case 0x36:
        p[0x110] = 2;
        break;
    case 0x37:
        p[0x110] = 3;
        break;
    case 0x38:
        p[0x110] = 5;
        p[0x111] = 1;
        break;
    case 0x39:
        p[0x110] = 6;
        p[0x111] = 1;
        break;
    case 0x3A:
        p[0x110] = 7;
        p[0x111] = 1;
        break;
    }

    *(u16*)(p + 6) &= 0xFFFC;
    *(void (**)(void))(p + 0x20) = fn_80125028;
    *(u8**)(p + 0x114) = arg1;
    *(f32*)(p + 0x80) = *(f32*)(arg1 + 0x10);
    *(f32*)(p + 0x84) = *(f32*)(arg1 + 0x14);
    *(f32*)(p + 0x88) = *(f32*)(arg1 + 0x18);
    *(u32*)(p + 0x90) = *(u32*)(arg1 + 0x20);
    *(u32*)(p + 0x94) = *(u32*)(arg1 + 0x24);
    *(u32*)(p + 0x98) = *(u32*)(arg1 + 0x28);
    *(s16*)(p + 0x108) = *(s16*)(arg1 + 0x2C);

    flag = 0;
    if (*(s8*)(p + 0x111) == 1 && (*(u8*)(arg1 + 0x31) & 0xF) != 0) {
        flag = 1;
    }
    p[0x118] = (flag != 0);

        if (*(s8*)(p + 0x118) == 0) {
            f32 f;
            if (fn_80108CD8((*(u16*)(arg1 + 0x30) >> 4) & 0x3FF, 0) == 0) goto fail;
            p[0x10A] = (*(u8*)(arg1 + 0x30) >> 6) & 3;
            p[0x10B] = (*(u16*)(arg1 + 0x30) >> 4) & 0xFF;
            if (*(u8*)(arg1 + 0x33) != 0) {
                f = lbl_8038A870 * (f32)*(u8*)(arg1 + 0x33);
            } else {
                f = lbl_8038A874;
            }
            *(f32*)(p + 0x10C) = f;
        }
    }
    return p;
fail:
    fn_8003CFD0(lbl_802B2900, p);
    return NULL;
}
