#include "types.h"

extern "C" {

void fn_800C6924(f32);

typedef struct {
    u8 pad[0x38];
    s32 f38;
    s32 f3c;
} Obj;

void fn_800A92F4(Obj* o) {
    f32 d = (f32)(o->f38 - o->f3c);
    f32 n = (f32)o->f38;

    fn_800C6924(d / n);
}

}
