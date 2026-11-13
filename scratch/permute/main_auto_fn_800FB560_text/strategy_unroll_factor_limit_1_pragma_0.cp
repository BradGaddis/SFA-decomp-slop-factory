#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct Particle {
    f32 x;          /* 0x00 */
    u8 pad04[0xC];
    f32 field10;    /* 0x10 */
    f32 field14;    /* 0x14 */
    f32 field18;    /* 0x18 */
    u8 pad1C[4];
    f32 field20;    /* 0x20 */
} Particle;

extern const f32 lbl_80389C48;

extern "C" void fn_8016F89C(Particle *p);

extern "C" void fn_800FB560(Particle *p, s32 a, f32 b, f32 c, f32 d, s32 n) {
    f32 base;
    f32 step;
    f32 k;
    f32 t;

    base = p->field20;
    if (a == -1) {
        step = b * base;
        k = lbl_80389C48;
        while (n > 0) {
            t = k * p->field18;
            p->field10 = t + c;
            p->field14 = d;
            fn_8016F89C(p);
            n--;
            p->x = p->x - step;
        }
    } else {
        step = p->field20 * b;
        while (n > 0) {
            t = (f32) (a % 10) * p->field18;
            p->field10 = c + t;
            p->field14 = d;
            fn_8016F89C(p);
            n--;
            p->x = p->x - step;
            a = a / 10;
        }
    }
}
