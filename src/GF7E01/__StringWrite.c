#include "types.h"

void *memcpy(void *dst, const void *src, u32 n);

typedef struct Buffer_801F76D8 {
    u8 *base; /* 0x0 */
    u32 size; /* 0x4 */
    u32 len;  /* 0x8 */
} Buffer_801F76D8;

u32 __StringWrite(Buffer_801F76D8 *buf, void *src, u32 arg2) {
    u32 n = buf->size - buf->len;

    if (buf->len + arg2 <= buf->size) {
        n = arg2;
    }
    memcpy(buf->base + buf->len, src, n);
    buf->len += n;
    return 1;
}
