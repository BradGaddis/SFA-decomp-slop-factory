#include "types.h"

typedef struct {
    u8 pad0[0xC8];
    u16 f_c8;
    u8 pad1[0x1C];
    u8 f_e6;
} Obj;

void fn_80032D40(Obj *self, u32 a) {
    self->f_e6 = a;
    self->f_c8 = self->f_c8 & 0xFFFF3FF0;
    if (a < 4) {
        self->f_c8 = self->f_c8 | ((1 << a) | 0xC000);
        self->f_e6 = a;
    } else {
        self->f_e6 = 6;
    }
}
