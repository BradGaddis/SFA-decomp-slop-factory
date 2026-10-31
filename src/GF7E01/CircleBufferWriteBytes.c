#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 *f4;
    u8 *f8;
    u32 fC;
    s32 f10;
    u32 f14;
    u8 f18[0x20];
} Buf;

void MWEnterCriticalSection(u8 *arg);
void fn_801EEF48(u8 *arg);

u32 CircleBufferWriteBytes(Buf *b, u8 *dst, u32 n) {
    u32 avail;

    if (n > b->f14) {
        return -1U;
    }
    MWEnterCriticalSection(b->f18);
    avail = b->fC - (u32) (b->f4 - b->f8);
    if (avail >= n) {
        memcpy(b->f4, dst, n);
        b->f4 += n;
    } else {
        memcpy(b->f4, dst, avail);
        memcpy(b->f8, dst + avail, n - avail);
        b->f4 = (b->f8 + n) - avail;
    }
    if (b->fC == (u32) (b->f4 - b->f8)) {
        b->f4 = b->f8;
    }
    b->f14 -= n;
    b->f10 += n;
    fn_801EEF48(b->f18);
    return 0U;
}
