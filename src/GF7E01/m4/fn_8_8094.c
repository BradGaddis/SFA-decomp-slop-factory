#include "types.h"

typedef struct {
    void *obj;                    /* 0x0 */
    u32 unk4;                     /* 0x4 */
    void (*cb)(void *);           /* 0x8 */
} S;

void fn_8_8094(S *s) {
    if (s->cb != 0) {
        s->cb(s->obj);
    }
}
