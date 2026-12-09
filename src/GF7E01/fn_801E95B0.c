#include "types.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 length;
    u32 position;
    u8  data[0x880];
} TRKBuffer;

s32 fn_801E95B0(TRKBuffer *buf, const u8 *data, s32 count) {
    s32 err;
    s32 e;
    u32 c;
    u32 pos;
    s32 i;

    i = 0;
    err = 0;

    for (; err == 0 && i < count; i++, data++) {
        pos = buf->position;
        c = *data;

        if (pos >= 0x880) {
            e = 0x301;
        } else {
            buf->position = pos + 1;
            e = 0;
            buf->data[pos] = c;
            buf->length++;
        }
        err = e;
    }
    return err;
}
