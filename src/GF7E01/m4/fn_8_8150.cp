#include "types.h"

struct Args {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
};

typedef void (*Cb)(u8 *self, Args *args);

struct Obj {
    u8 *a00;
    u8 pad04[0x10];
    Cb a14;
};

extern "C" void fn_8_8150(Obj *self, u32 a, u32 b, u32 c, u32 d) {
    Cb cb = self->a14;
    if (cb != 0) {
        Args args;
        args.f0 = a;
        args.f4 = b;
        args.f8 = d;
        args.fC = d + 0x10;
        args.f10 = c;
        cb(self->a00, &args);
    }
}
