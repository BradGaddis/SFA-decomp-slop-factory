#include "types.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 length;
    u32 position;
    u8  data[0x880];
} TRKBuffer;

s32 fn_801E95B0(TRKBuffer * __restrict buf, const u8 * __restrict data, s32 count) {
    TRKBuffer *self = buf;
    s32 err;
    s32 e;
    s32 i;

    i = 0;
    err = 0;

    for (; err == 0 && i < count; i++, data++) {
        u32 pos = self->position;
        u8 c = *data;

        if (pos >= 0x880) {
            e = 0x301;
        } else {
            self->position = pos + 1;
            e = 0;
            self->data[pos] = c;
            self->length++;
        }
        err = e;
    }
    return err;
}
