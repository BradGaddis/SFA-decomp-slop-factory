#include "types.h"

/* Shared node type: only the offsets this unit touches are named. */
typedef struct {
    u8 pad00[0x04];
    s32 mode;                                       /* 0x04 */
    u32 f08;                                        /* 0x08 */
    s32 f0C;                                        /* 0x0C */
    u8 pad10[0x04];
    s32 f14;                                        /* 0x14 */
    u32 f18;                                        /* 0x18 */
    u8 pad1C[0x08];
    u32 f24;                                        /* 0x24 */
    u32 f28;                                        /* 0x28 */
    u8 pad2C[0x0C];
    u32 f38;                                        /* 0x38 */
    u8 pad3C[0x04];
    u32 f40;                                        /* 0x40 */
    u32 f44;                                        /* 0x44 */
    s32 f48;                                        /* 0x48 */
    u8 pad4C[0x28];
    s32 f74;                                        /* 0x74 */
} Node;

/* Per-case work block: six copied words, then the descriptor handed to the
   draw helpers (base/f4/count/stride). */
typedef struct {
    u32 x0;                                         /* 0x00 */
    u32 x1;                                         /* 0x04 */
    u32 x2;                                         /* 0x08 */
    u32 y0;                                         /* 0x0C */
    u32 y1;                                         /* 0x10 */
    u32 y2;                                         /* 0x14 */
    u32 pad18;                                      /* 0x18 */
    u32 base;                                       /* 0x1C */
    u32 f4;                                         /* 0x20 */
    s32 count;                                      /* 0x24 */
    s32 stride;                                     /* 0x28 */
    u32 tail2C;                                     /* 0x2C */
    u32 tail30;                                     /* 0x30 */
} Blk;

extern s32 fn_801AD550(Node *o);
extern s32 fn_801ADB34(Node *o);
extern void fn_801ADC00(u32 *q);
extern void fn_801E7828(u32 *v, u32 *q, u32 mode);
extern s32 fn_801AD658(Node *o, Node *d, u32 mode);
extern u32 fn_801ADAD0(Node *o, s32 mode);
extern void fn_801AF4EC(Node *o, Node *d, u32 base);
extern void fn_801E81F8(u32 a, u32 b, u32 c, u32 e);
extern void fn_801ADC44(Node *o, Node *d, void *tbl);
extern u8 lbl_80219F30[];

void fn_801AF6EC(Node *o, Node *d, u32 *base) {
    s32 mode = o->mode;

    switch (mode) {
    case 0x11: {
        Blk b2;
        if (fn_801AD550(o) != 1) {
            b2.x0 = d->mode;
            b2.x1 = d->f14;
            b2.x2 = d->f24;
            b2.y0 = d->f08;
            b2.y1 = d->f18;
            b2.y2 = d->f28;
            b2.base = (u32) base;
            b2.f4 = d->f44;
            if (fn_801ADB34(o) == 1) {
                b2.count = d->f48 / 2;
            } else {
                b2.count = d->f48;
            }
            if (o->f0C == 0) {
                b2.stride = d->f08 * 4;
            } else if (o->f14 == 0) {
                b2.stride = o->f0C / 4;
            } else {
                b2.stride = o->f0C;
            }
            if (o->f74 == 1) {
                fn_801ADC00(&b2.base);
            }
            if (d->f74 == 1) {
                fn_801E7828(&b2.x0, &b2.base, 0);
            } else {
                fn_801E7828(&b2.x0, &b2.base, 0);
            }
        } else {
            Blk b1;
            u32 t;
            fn_801AD658(o, d, 0x15);
            b1.x0 = d->mode;
            b1.x1 = d->f14;
            b1.x2 = d->f24;
            b1.y0 = d->f08;
            b1.y1 = d->f18;
            b1.y2 = d->f28;
            b1.base = (u32) base;
            b1.f4 = d->f44;
            if (fn_801ADB34(o) == 1) {
                b1.count = d->f48 / 2;
            } else {
                b1.count = d->f48;
            }
            if (o->f0C == 0) {
                b1.stride = d->f08 * 4;
            } else if (o->f14 == 0) {
                b1.stride = o->f0C / 4;
            } else {
                b1.stride = o->f0C;
            }
            if (o->f74 == 1) {
                fn_801ADC00(&b1.base);
            }
            t = o->f40;
            if (d->f74 == 1) {
                if (t) {
                    fn_801E7828(&b1.x0, &b1.base, t);
                } else {
                    fn_801E7828(&b1.x0, &b1.base, 0);
                }
            } else {
                if (t) {
                    fn_801E7828(&b1.x0, &b1.base, t);
                } else {
                    fn_801E7828(&b1.x0, &b1.base, 0);
                }
            }
        }
        break;
    }
    case 0x101: {
        Blk b3;
        b3.x0 = d->mode;
        b3.x1 = d->f14;
        b3.x2 = d->f24;
        b3.y0 = d->f08;
        b3.y1 = d->f18;
        b3.y2 = d->f28;
        b3.base = (u32) base;
        b3.f4 = d->f44;
        if (fn_801ADB34(o) == 1) {
            b3.count = d->f48 / 2;
        } else {
            b3.count = d->f48;
        }
        if (o->f0C == 0) {
            b3.stride = d->f08 * 4;
        } else if (o->f14 == 0) {
            b3.stride = o->f0C / 4;
        } else {
            b3.stride = o->f0C;
        }
        if (o->f74 == 1) {
            fn_801ADC00(&b3.base);
        }
        if (d->f74 == 1) {
            fn_801E7828(&b3.x0, &b3.base, 0);
        } else {
            fn_801E7828(&b3.x0, &b3.base, 0);
        }
        break;
    }
    case 0xF1:
        fn_801E81F8(d->mode, (u32) base, d->f08, d->f0C);
        break;
    case 0x21:
        fn_801AD658(o, d, 1);
        fn_801AF4EC(o, d, (u32) base);
        break;
    case 0x31: {
        Blk b4;
        u32 t;
        fn_801AD658(o, d, 2);
        b4.x0 = d->mode;
        b4.x1 = d->f14;
        b4.x2 = d->f24;
        b4.y0 = d->f08;
        b4.y1 = d->f18;
        b4.y2 = d->f28;
        b4.base = (u32) base;
        b4.f4 = d->f44;
        if (fn_801ADB34(o) == 1) {
            b4.count = d->f48 / 2;
        } else {
            b4.count = d->f48;
        }
        if (o->f0C == 0) {
            b4.stride = d->f08 * 4;
        } else if (o->f14 == 0) {
            b4.stride = o->f0C / 4;
        } else {
            b4.stride = o->f0C;
        }
        if (o->f74 == 1) {
            fn_801ADC00(&b4.base);
        }
        t = o->f40;
        if (d->f74 == 1) {
            if (t) {
                fn_801E7828(&b4.x0, &b4.base, t);
            } else {
                fn_801E7828(&b4.x0, &b4.base, 0);
            }
        } else {
            if (t) {
                fn_801E7828(&b4.x0, &b4.base, t);
            } else {
                fn_801E7828(&b4.x0, &b4.base, 0);
            }
        }
        break;
    }
    case 0x41:
    case 0x51:
    case 0x61: {
        Blk b5;
        u32 t;
        fn_801AD658(o, d, fn_801ADAD0(o, mode));
        b5.x0 = d->mode;
        b5.x1 = d->f14;
        b5.x2 = d->f24;
        b5.y0 = d->f08;
        b5.y1 = d->f18;
        b5.y2 = d->f28;
        b5.base = (u32) base;
        b5.f4 = d->f44;
        if (fn_801ADB34(o) == 1) {
            b5.count = d->f48 / 2;
        } else {
            b5.count = d->f48;
        }
        if (o->f0C == 0) {
            b5.stride = d->f08 * 4;
        } else if (o->f14 == 0) {
            b5.stride = o->f0C / 4;
        } else {
            b5.stride = o->f0C;
        }
        if (o->f74 == 1) {
            fn_801ADC00(&b5.base);
        }
        t = o->f40;
        if (d->f74 == 1) {
            if (t) {
                fn_801E7828(&b5.x0, &b5.base, t);
            } else {
                fn_801E7828(&b5.x0, &b5.base, 0);
            }
        } else {
            if (t) {
                fn_801E7828(&b5.x0, &b5.base, t);
            } else {
                fn_801E7828(&b5.x0, &b5.base, 0);
            }
        }
        break;
    }
    case 0x1001: {
        Blk b6;
        u32 t;
        fn_801AD658(o, d, 0x15);
        b6.x0 = d->mode;
        b6.x1 = d->f14;
        b6.x2 = d->f24;
        b6.y0 = d->f08;
        b6.y1 = d->f18;
        b6.y2 = d->f28;
        b6.base = (u32) base;
        b6.f4 = d->f44;
        if (fn_801ADB34(o) == 1) {
            b6.count = d->f48 / 2;
        } else {
            b6.count = d->f48;
        }
        if (o->f0C == 0) {
            b6.stride = d->f08 * 4;
        } else if (o->f14 == 0) {
            b6.stride = o->f0C / 4;
        } else {
            b6.stride = o->f0C;
        }
        if (o->f74 == 1) {
            fn_801ADC00(&b6.base);
        }
        t = o->f40;
        if (d->f74 == 1) {
            if (t) {
                fn_801E7828(&b6.x0, &b6.base, t);
            } else {
                fn_801E7828(&b6.x0, &b6.base, 0);
            }
        } else {
            if (t) {
                fn_801E7828(&b6.x0, &b6.base, t);
            } else {
                fn_801E7828(&b6.x0, &b6.base, 0);
            }
        }
        break;
    }
    case 0x71:
    case 0x111:
    default:
        fn_801ADC44(o, d, lbl_80219F30);
        break;
    }
}
