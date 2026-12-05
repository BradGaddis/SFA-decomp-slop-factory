#include "types.h"

typedef struct {
    u32 w0;
    u8 b4;
    u8 b5;
    u16 h6;
    u32 w8;
    u32 wC;
    u32 w10;
    u32 w14;
    u32 w18;
    u32 w1C;
} Hdr;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
} Elem;

typedef struct {
    u32 pad00[5];
    u32 f14;
    u32 pad18[8];
    s16 f38;
    u32 pad3C;
} Arg;

__declspec(section ".data") extern Hdr lbl_8029B148;
__declspec(section ".data") extern Elem lbl_8029B008[];
extern s32 lbl_80385BDC;
extern s32 lbl_80385BE4;
extern s32 lbl_80385BE8;
extern s32 lbl_80385BEC;
extern s16 lbl_80385BF4;
extern s16 lbl_80385BF6;
extern u8 *lbl_80385BF8;

extern char lbl_80201858[];

void fn_8001A598();
void DCFlushRange();
s32 fn_8017AF20();
void fn_8001747C(char *, ...);
void fn_8001A658();

static inline s32 flush_queue(void) {
    s32 ret;
    s32 acc;
    s32 n;
    s32 t0;
    s32 t1;
    u8 *p;
    Hdr *hp;
    Elem *q;

    ret = 1;
    acc = 0x10000;
    q = lbl_8029B008;
    while (acc > 0) {
        if (lbl_80385BF6 <= 0) {
            break;
        }
        p = lbl_80385BF8;
        hp = (Hdr *) (p - 0x20);
        hp->w0 = lbl_8029B148.w0;
        hp->b4 = lbl_8029B148.b4;
        hp->b5 = lbl_8029B148.b5;
        hp->h6 = lbl_8029B148.h6;
        t0 = lbl_8029B148.w8;
        t1 = lbl_8029B148.wC;
        hp->w8 = t0;
        hp->wC = t1;
        t0 = lbl_8029B148.w10;
        t1 = lbl_8029B148.w14;
        hp->w10 = t0;
        hp->w14 = t1;
        t0 = lbl_8029B148.w18;
        t1 = lbl_8029B148.w1C;
        hp->w18 = t0;
        hp->w1C = t1;
        ret = fn_8017AF20(hp, 0, 0, q->a + 2);
        if (ret == 1) {
            lbl_80385BF6 = lbl_80385BF6 - 1;
            n = *(s32 *) lbl_80385BF8;
            lbl_80385BF8 += n;
            acc -= n;
            continue;
        }
        fn_8001747C(lbl_80201858, lbl_80385BF6);
        lbl_80385BE8 = 4;
        ret = -1;
        break;
    }
    if (lbl_80385BF6 <= 0) {
        ret = 0;
        lbl_80385BF4 = 0;
    }
    return ret;
}

s32 fn_800174CC(s32 arg0) {
    Arg sp8;
    u8 *base;
    s32 result;
    Elem *base008;
    s32 i;
    s32 m;
    s32 t0;
    s32 t1;
    u8 *p;

    if (lbl_80385BEC <= 0) {
        return -1;
    }
    base = (u8 *) (lbl_80385BDC + lbl_80385BE4);
    base008 = lbl_8029B008;
    fn_8001A598(arg0, &sp8);
    if (sp8.f38 == 3) {
        if (lbl_80385BF4 == 0) {
            DCFlushRange(base, sp8.f14);
            p = (u8 *) (lbl_80385BDC + lbl_80385BE4);
            lbl_8029B148.w0 = *(s32 *) (p + 0);
            lbl_8029B148.b4 = p[4];
            lbl_8029B148.b5 = p[5];
            lbl_8029B148.h6 = *(u16 *) (p + 6);
            t0 = *(s32 *) (p + 8);
            t1 = *(s32 *) (p + 0xC);
            lbl_8029B148.w8 = t0;
            lbl_8029B148.wC = t1;
            t0 = *(s32 *) (p + 0x10);
            t1 = *(s32 *) (p + 0x14);
            lbl_8029B148.w10 = t0;
            lbl_8029B148.w14 = t1;
            t0 = *(s32 *) (p + 0x18);
            t1 = *(s32 *) (p + 0x1C);
            lbl_8029B148.w18 = t0;
            lbl_8029B148.w1C = t1;
            lbl_80385BF6 = *(u16 *) (p + 6);
            lbl_8029B148.h6 = 1;
            lbl_80385BF8 = p + 0x20;
            lbl_80385BF4 = 1;
            result = flush_queue();
        } else {
            lbl_80385BF4 = 1;
            result = flush_queue();
        }
    } else {
        lbl_80385BE8 = 0x10;
        result = -1;
    }
    if (result < 0) {
        u8 *arr8;
        Elem *dst;
        s32 j;
        s32 k;

        fn_8001A658(base008->e);
        if (lbl_80385BEC > 0) {
            m = lbl_80385BEC - 1;
            if (m > 0) {
                arr8 = (u8 *) &lbl_8029B008;
                dst = lbl_8029B008;
                j = (u32) m >> 2;
                i = 0;
                if (j != 0) {
                    do {
                        dst[0] = *(Elem *) (arr8 + (i + 1) * 0x14);
                        dst[1] = *(Elem *) (arr8 + (i + 2) * 0x14);
                        dst[2] = *(Elem *) (arr8 + (i + 3) * 0x14);
                        dst[3] = *(Elem *) (arr8 + (i + 4) * 0x14);
                        i += 4;
                        dst += 4;
                    } while (--j != 0);
                }
                k = m & 3;
                if (k != 0) {
                    do {
                        *dst = *(Elem *) (arr8 + (i + 1) * 0x14);
                        i++;
                        dst++;
                    } while (--k != 0);
                }
            }
            lbl_80385BEC = m;
        }
    }
    return result;
}
