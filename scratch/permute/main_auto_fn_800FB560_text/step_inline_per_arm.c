#include "types.h"

typedef struct Particle {
    f32 x; u8 pad04[0xC]; f32 field10; f32 field14; f32 field18; u8 pad1C[4]; f32 field20;
} Particle;

extern const f32 lbl_80389C48;
extern "C" void fn_8016F89C(Particle *p);

extern "C" void fn_800FB560(Particle *p, s32 a, f32 b, f32 c, f32 d, s32 n) {
    f32 base = p->field20;
    f32 k, t;
    if (a == -1) {
        k = lbl_80389C48;
        while (n > 0) {
            t = k * p->field18;
            p->field10 = t + c;
            p->field14 = d;
            fn_8016F89C(p);
            n--;
            p->x = p->x - b * base;
        }
    } else {
        while (n > 0) {
            t = (f32) (a % 10) * p->field18;
            p->field10 = c + t;
            p->field14 = d;
            fn_8016F89C(p);
            n--;
            p->x = p->x - b * base;
            a = a / 10;
        }
    }
}
