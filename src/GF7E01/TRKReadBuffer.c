#include "types.h"

extern void fn_80003488(void *, u8 *, u32);
typedef struct { u8 pad[8]; u32 len; u32 pos; u8 data[1]; } S;
s32 TRKReadBuffer(S *s, u8 *buf, u32 len) {
    s32 err;
    u32 avail;

    err = 0;
    if (len == 0) return 0;
    avail = s->len - s->pos;
    if (len > avail) {
        err = 0x302;
        len = avail;
    }
    fn_80003488(buf, s->data + s->pos, len);
    s->pos += len;
    return err;
}
