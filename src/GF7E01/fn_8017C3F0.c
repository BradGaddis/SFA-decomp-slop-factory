#include "types.h"

typedef struct {
    void *f0;
    u8 pad4[4];
    u32 f8;
} Obj;

u32 fn_801778D0(void *arg);

u32 fn_8017C3F0(Obj *p) {
    void *r = p->f0;

    if (r != 0) {
        r = (void *) fn_801778D0(r);
    }
    p->f0 = 0;
    p->f8 = 0;
    return (u32) r;
}
