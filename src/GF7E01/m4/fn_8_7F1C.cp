#include "types.h"

__declspec(section ".rodata") extern const f32 lbl_8_rodata_3D8;

struct Info {
    s32 a;   // 0x0
    s32 b;   // 0x4
    f32 c;   // 0x8
    f32 d;   // 0xC
    u32 e;   // 0x10
    u32 f;   // 0x14
    u32 g;   // 0x18
};

struct Pos {
    u32 x;    // 0x0
    u32 pad4;  // 0x4
    f32 y;    // 0x8
    f32 z;    // 0xC
};

struct Deep {
    u8 pad0[0x94];
    u32 id94;  // 0x94
};

struct Src {
    u8 pad0[0xC];
    Pos *posC;    // 0xC
    u8 pad10[0x14];
    Deep *deep24;  // 0x24
};

struct Self {
    u8 *p0;  // 0x0
    u8 pad4[0x18];
    void (*cb1C)(u8 *, Info *);  // 0x1C
};

extern "C" void fn_8_7F1C(Self *self, u32 unused, Src *s, u32 c, u32 d) {
    if (self->cb1C != 0) {
        Info info;
        if (s == 0) {
            info.a = -1;
            info.b = -1;
            info.c = lbl_8_rodata_3D8;
            info.d = lbl_8_rodata_3D8;
        } else {
            info.a = s->deep24->id94;
            info.b = s->posC->x;
            info.c = s->posC->y;
            info.d = s->posC->z;
        }
        info.e = d;
        info.f = d + 0x10;
        info.g = c;
        self->cb1C(self->p0, &info);
    }
}
