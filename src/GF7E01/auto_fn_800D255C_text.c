#include "types.h"

typedef struct Ref { u8 *p; u32 id; } Ref;

extern const f32 lbl_8038938C;
extern void fn_800D5B94(u8 *p, f32 *a, f32 *b);

void fn_800D255C(Ref *arg0, f64 farg0, f64 farg1, f64 farg2) {
    Ref v = *arg0;
    f32 buf[6];
    u8 ok;
    ok = 0;
    if (arg0->p != 0 && *(u32 *) arg0->p == arg0->id) ok = 1;
    if (ok) {
        buf[0] = farg0; buf[1] = farg1; buf[2] = farg2;
        buf[3] = lbl_8038938C; buf[4] = lbl_8038938C; buf[5] = lbl_8038938C;
        ok = 0;
        if (v.p != 0 && *(u32 *) v.p == v.id) ok = 1;
        fn_800D5B94(ok ? v.p : 0, buf, buf + 3);
    }
}
