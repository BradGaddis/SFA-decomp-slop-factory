#include "types.h"

typedef struct {
    u8 pad0[0x20];
    s16 f20;
    s16 f22;
    s16 f24;
} Obj;

u32 fn_8017BD24(Obj *p) {
    p->f24 = p->f24 - 1;
    if (p->f24 < 0) {
        p->f24 = 0;
    }
    return (u32) (u8) (p->f20 == 0);
}
