#include "types.h"

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    u8 buf[0x880];
} Buffer;

void fn_80003488(void *dst, const void *src, u32 n);

s32 TRKAppendBuffer(Buffer *buf, const void *src, u32 n) {
    s32 err;
    u32 pos;

    err = 0;
    if (n == 0) {
        return 0;
    }
    pos = buf->f0C;
    if (0x880 - pos < n) {
        err = 0x301;
        n = 0x880 - pos;
    }
    if (n == 1) {
        buf->buf[pos] = *(const u8 *)src;
    } else {
        fn_80003488(&buf->buf[pos], src, n);
    }
    buf->f0C += n;
    buf->f08 = buf->f0C;
    return err;
}
