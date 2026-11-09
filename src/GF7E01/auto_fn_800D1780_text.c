#include "types.h"
typedef struct { void *p; u32 v; } Head;
typedef union { u32 w; u8 b[4]; } Ev;
extern void fn_800D5908(void *self, void *ev, u32 mask);
extern u32 lbl_8038B69C;

void fn_800D1780(Head *arg0, u8 a, u8 b, u8 c, u8 d, u32 mask) {
    Head h = *arg0;
    Ev ev;
    u8 ok;
    ev.w = lbl_8038B69C;
    ev.b[0] = a; ev.b[1] = b; ev.b[2] = c; ev.b[3] = d;
    ok = 0;
    if (h.p != 0 && *(u32 *)h.p == h.v) ok = 1;
    if (ok != 0) {
        u32 w;
        u32 *wp = &w;
        u8 ok2 = 0;
        if (h.p != 0 && *(u32 *)h.p == h.v) ok2 = 1;
        w = ev.w;
        fn_800D5908(ok2 != 0 ? h.p : 0, wp, mask);
    }
}
