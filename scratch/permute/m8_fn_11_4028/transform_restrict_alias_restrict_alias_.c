#include "types.h"

typedef struct {
    u8 pad0[0x220];
    u32 unk220;
    u32 unk224;
} Obj;

typedef struct {
    u8 pad0[0x2a];
    u8 unk2a;
} Arg;

extern u32 fn_80057218(u32 *, Arg *, u32);
extern u32 fn_8001F928(Obj *, Arg *, u32);

u32 fn_11_4028(Obj * __restrict a, Arg * __restrict b, u32 c) {
    Obj *self = a;
    u32 *p;

    if (b->unk2a != 0) {
        return 0;
    }
    p = (u32 *)self->unk220;
    if (p != 0 && *p == self->unk224) {
        p = (u32 *)self->unk220;
    } else {
        p = 0;
    }
    if (p != 0) {
        fn_80057218(p, b, c);
    }
    return fn_8001F928(self, b, c);
}
