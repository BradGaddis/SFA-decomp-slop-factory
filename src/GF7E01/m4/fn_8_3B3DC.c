#include "types.h"

typedef struct S { u32 n; u32 pad; u8 *p; } S;

extern u8 __files[];
extern u8 lbl_8_rodata_AB4[];
extern void fn_801F7510(u8 *, u8 *, ...);
extern void abort(void);
extern void *fn_8_4A2A8(void *, S *, u32, u32, void *);

void *fn_8_3B3DC(void *dst, S *src, u32 off, u32 n1) {
    u32 sp10;
    u32 spC;
    u32 sp8;
    u32 cnt;
    u32 *v;

    sp8 = n1;
    if (off > src->n) {
        fn_801F7510(__files + 0xA0, lbl_8_rodata_AB4);
        abort();
    }
    sp10 = src->n - off;
    v = &sp8;
    if (sp10 < sp8) {
        v = &sp10;
    }
    cnt = *v;
    return fn_8_4A2A8(dst, src, off, cnt, &spC);
}
