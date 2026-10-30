#include "types.h"

extern void fn_8003D75C(void *);

typedef struct DST {
    u8 pad_000[0x388];
    f32 f_388;
    f32 f_38C;
    f32 f_390;
} DST;

void fn_17_ADA8(u8 *p) {
    DST *q;
    fn_8003D75C(p);
    q = (DST *)*(void **)((u8 *)*(void **)(p + 0x10) + 0x12C);
    if (q != 0) {
        q->f_388 = *(f32 *)(p + 0x70);
        q->f_38C = *(f32 *)(p + 0x74);
        q->f_390 = *(f32 *)(p + 0x78);
    }
}
