#include "types.h"

typedef struct {
    f64 d;
    f32 x;
    f32 y;
} Elem;

typedef struct {
    u16 h;
} Hdr;

typedef struct {
    Elem tbl[0x20];    /* 0x000 */
    u32 arr[0x20];     /* 0x200 */
    u32 unk_280;       /* 0x280 */
    u32 **cur;         /* 0x284 */
} Work;

extern "C" u32 fn_801F10E0(Work *w, Hdr **arg1) {
    u16 h;
    u32 *end;
    u8 *s;
    Elem *sp;
    s32 n;
    s32 x;
    s32 i;

    h = (*arg1)->h;
    end = *w->cur;
    n = (h >> 6) & 0x1F;
    if ((h >> 1) & 1) {
        sp = (Elem *)end - n;
        s = (u8 *)sp;
    } else {
        s = (u8 *)end - n * 8;
    }
    if ((h >> 1) & 1) {
        for (i = 0x20 - n; i < 0x20; i++, sp++) {
            w->tbl[i].x = sp->x;
            w->tbl[i].y = sp->y;
            w->tbl[i].d = sp->d;
        }
    } else {
        f64 *fp = (f64 *)s;
        for (i = 0x20 - n; i < 0x20; i++) {
            w->tbl[i].d = *fp++;
        }
    }
    x = (*arg1)->h >> 11;
    {
        u32 *up = (u32 *)s - x;
        for (i = 0x20 - x; i < 0x20; i++) {
            w->arr[i] = *up++;
        }
    }
    w->cur = (u32 **)end;
    return end[1];
}
