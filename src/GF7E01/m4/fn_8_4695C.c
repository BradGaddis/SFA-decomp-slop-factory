#include "types.h"

typedef struct {
    u8 pad[0x18];
    void *f18;
    u8 pad1C[8];
    s32 count;
    void **list;
} S;

extern void fn_8_50930(void *, void *);

void fn_8_4695C(S *s) {
    void **end = s->list + s->count;
    void **p = s->list;

    for (; p != end; p++) {
        if (*p != 0) {
            fn_8_50930(s->f18, *p);
        }
    }
}
