#include "types.h"

typedef struct {
    u8 pad00[0x18];
    u32 dst;    /* 0x18 */
    u32 pad1C;
    u32 stride; /* 0x20 */
    u32 src;    /* 0x24 */
} CopyArg;

void fn_801B867C(CopyArg *arg0) {
    u8 *src;

    src = (u8 *) arg0->src;
    __dcbt(src, 0);
    switch (arg0->src & 7) {
    case 0: {
        u32 stride;
        u8 *d;
        f64 v0, v1, v2, v3, v4, v5, v6, v7;

        u8 *p;

        stride = arg0->stride;
        d = (u8 *) arg0->dst;
        p = src;
        v1 = *(f64 *)(p += stride);
        v2 = *(f64 *)(p += stride);
        v3 = *(f64 *)(p += stride);
        v4 = *(f64 *)(p += stride);
        v5 = *(f64 *)(p += stride);
        v6 = *(f64 *)(p += stride);
        v7 = *(f64 *)(p += stride);
        v0 = *(f64 *) src;
        *(f64 *) (d + 0x00) = v0;
        *(f64 *) (d + 0x08) = v1;
        *(f64 *) (d + 0x10) = v2;
        *(f64 *) (d + 0x18) = v3;
        *(f64 *) (d + 0x20) = v4;
        *(f64 *) (d + 0x28) = v5;
        *(f64 *) (d + 0x30) = v6;
        *(f64 *) (d + 0x38) = v7;
        return;
    }
    case 4: {
        u32 stride;
        u8 *d;
        u8 *p;
        u32 w0;
        u32 w1;

        stride = arg0->stride;
        p = src;
        d = (u8 *) arg0->dst;
        w0 = *(u32 *) p;
        w1 = *(u32 *) (p + 4);
        *(u32 *) (d + 0x00) = w0;
        *(u32 *) (d + 0x04) = w1;
        w0 = *(u32 *)(p += stride);
        w1 = *(u32 *) (p + 4);
        *(u32 *) (d + 0x08) = w0;
        *(u32 *) (d + 0x0C) = w1;
        w0 = *(u32 *)(p += stride);
        w1 = *(u32 *) (p + 4);
        *(u32 *) (d + 0x10) = w0;
        *(u32 *) (d + 0x14) = w1;
        w0 = *(u32 *)(p += stride);
        w1 = *(u32 *) (p + 4);
        *(u32 *) (d + 0x18) = w0;
        *(u32 *) (d + 0x1C) = w1;
        w0 = *(u32 *)(p += stride);
        w1 = *(u32 *) (p + 4);
        *(u32 *) (d + 0x20) = w0;
        *(u32 *) (d + 0x24) = w1;
        w0 = *(u32 *)(p += stride);
        w1 = *(u32 *) (p + 4);
        *(u32 *) (d + 0x28) = w0;
        *(u32 *) (d + 0x2C) = w1;
        w0 = *(u32 *)(p += stride);
        w1 = *(u32 *) (p + 4);
        *(u32 *) (d + 0x30) = w0;
        *(u32 *) (d + 0x34) = w1;
        w0 = *(u32 *)(p += stride);
        w1 = *(u32 *) (p + 4);
        *(u32 *) (d + 0x38) = w0;
        *(u32 *) (d + 0x3C) = w1;
        return;
    }
    case 2:
    case 6: {
        u32 stride;
        u32 step;
        u8 *d;
        u8 *p;
        u32 i;
        u16 a;
        u32 w1;
        s16 c;

        stride = arg0->stride;
        p = src;
        d = (u8 *) arg0->dst;
        step = stride & ~1u;
        for (i = 2; i != 0; i--) {
            a = *(u16 *) p;
            w1 = *(u32 *) (p + 2);
            c = *(u16 *) (p + 6);
            *(u32 *) (d + 0x00) = (a << 16) | (w1 >> 16);
            *(u32 *) (d + 0x04) = (w1 << 16) | (u32) c;
            p += step;
            a = *(u16 *) p;
            w1 = *(u32 *) (p + 2);
            c = *(u16 *) (p + 6);
            *(u32 *) (d + 0x08) = (a << 16) | (w1 >> 16);
            *(u32 *) (d + 0x0C) = (w1 << 16) | c;
            p += step;
            a = *(u16 *) p;
            w1 = *(u32 *) (p + 2);
            c = *(u16 *) (p + 6);
            *(u32 *) (d + 0x10) = (a << 16) | (w1 >> 16);
            *(u32 *) (d + 0x14) = (w1 << 16) | c;
            p += step;
            a = *(u16 *) p;
            w1 = *(u32 *) (p + 2);
            c = *(u16 *) (p + 6);
            *(u32 *) (d + 0x18) = (a << 16) | (w1 >> 16);
            *(u32 *) (d + 0x1C) = (w1 << 16) | c;
            p += step;
            d += 0x20;
        }
        return;
    }
    case 1:
    case 5: {
        u32 stride;
        u32 step;
        u8 *d;
        u8 *p;

        stride = arg0->stride;
        p = src - 1;
        d = (u8 *) arg0->dst;
        step = stride * 2;
        __dcbt(p, stride);
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 b = *(u8 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x00) = (w1 >> 24) | (w0 << 8);
            *(u32 *) (d + 0x04) = (w1 << 8) | b;
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 b = *(u8 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x08) = (w1 >> 24) | (w0 << 8);
            *(u32 *) (d + 0x0C) = (w1 << 8) | b;
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 b = *(u8 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x10) = (w1 >> 24) | (w0 << 8);
            *(u32 *) (d + 0x14) = (w1 << 8) | b;
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 b = *(u8 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x18) = (w1 >> 24) | (w0 << 8);
            *(u32 *) (d + 0x1C) = (w1 << 8) | b;
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 b = *(u8 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x20) = (w1 >> 24) | (w0 << 8);
            *(u32 *) (d + 0x24) = (w1 << 8) | b;
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 b = *(u8 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x28) = (w1 >> 24) | (w0 << 8);
            *(u32 *) (d + 0x2C) = (w1 << 8) | b;
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 b = *(u8 *) (p + 8);
            p += stride;
            *(u32 *) (d + 0x30) = (w1 >> 24) | (w0 << 8);
            *(u32 *) (d + 0x34) = (w1 << 8) | b;
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 b = *(u8 *) (p + 8);
            *(u32 *) (d + 0x38) = (w1 >> 24) | (w0 << 8);
            *(u32 *) (d + 0x3C) = (w1 << 8) | b;
        }
        return;
    }
    case 3:
    case 7: {
        u32 stride;
        u32 step;
        u8 *d;
        u8 *p;

        stride = arg0->stride;
        p = src - 3;
        d = (u8 *) arg0->dst;
        step = stride * 2;
        __dcbt(p, stride);
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 w2 = *(u32 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x00) = (w1 >> 8) | (w0 << 24);
            *(u32 *) (d + 0x04) = (w2 >> 8) | (w1 << 24);
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 w2 = *(u32 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x08) = (w1 >> 8) | (w0 << 24);
            *(u32 *) (d + 0x0C) = (w2 >> 8) | (w1 << 24);
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 w2 = *(u32 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x10) = (w1 >> 8) | (w0 << 24);
            *(u32 *) (d + 0x14) = (w2 >> 8) | (w1 << 24);
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 w2 = *(u32 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x18) = (w1 >> 8) | (w0 << 24);
            *(u32 *) (d + 0x1C) = (w2 >> 8) | (w1 << 24);
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 w2 = *(u32 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x20) = (w1 >> 8) | (w0 << 24);
            *(u32 *) (d + 0x24) = (w2 >> 8) | (w1 << 24);
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 w2 = *(u32 *) (p + 8);
            __dcbt(p, step);
            p += stride;
            *(u32 *) (d + 0x28) = (w1 >> 8) | (w0 << 24);
            *(u32 *) (d + 0x2C) = (w2 >> 8) | (w1 << 24);
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 w2 = *(u32 *) (p + 8);
            p += stride;
            *(u32 *) (d + 0x30) = (w1 >> 8) | (w0 << 24);
            *(u32 *) (d + 0x34) = (w2 >> 8) | (w1 << 24);
        }
        {
            u32 w0 = *(u32 *) p;
            u32 w1 = *(u32 *) (p + 4);
            u32 w2 = *(u32 *) (p + 8);
            *(u32 *) (d + 0x38) = (w1 >> 8) | (w0 << 24);
            *(u32 *) (d + 0x3C) = (w2 >> 8) | (w1 << 24);
        }
        return;
    }
    }
}
