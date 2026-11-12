#include "types.h"

extern s32 fn_801CEB3C(u8 *arg0, s32 arg1);

typedef struct {
    u8 pad[0x1340];
    void *data;      /* 0x1340 */
    s32 cap;         /* 0x1344 */
    s32 count;       /* 0x1348 */
    s32 head;        /* 0x134C */
} Buffer;

s32 fn_801D89A0(u8 *arg0, s32 arg1, f64 *arg2, s32 *arg3) {
    Buffer *p;
    f64 *dst;
    s32 next;
    s32 newhead;
    s32 r;

    *arg3 = 0;
    if (*(s64 *) arg2 > 0) {
        return 0;
    }
    p = (Buffer *) (arg0 + arg1 * 0x74);
    if (p->data == NULL) {
        return 0;
    }
    if (p->count == p->cap) {
        r = -1;
        *arg3 = 1;
    } else {
        next = p->head + 1;
        dst = (f64 *) p->data + p->head * 2;
        dst[0] = arg2[0];
        dst[1] = arg2[1];
        newhead = (next < p->cap) ? next : next - p->cap;
        p->count = p->count + 1;
        p->head = newhead;
        if (p->count >= p->cap) {
            *arg3 = 1;
        } else {
            *arg3 = 0;
        }
        r = 0;
    }
    if (r == -1) {
        return fn_801CEB3C(arg0, -0xFFFBDF);
    }
    return 0;
}
