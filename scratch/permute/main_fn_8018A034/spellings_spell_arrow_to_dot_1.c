#include "types.h"
extern const f64 lbl_8038AF90;
extern u8 lbl_802FCB48[];
typedef struct { u8 pad00[4]; f32 f04; u8 pad08[4]; u8 state; u8 pad0D[3]; s32 timer; f32 reset; f32 rate; u8 pad1C[4]; } Entry;
s32 fn_8018A034(s32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    Entry *p = (Entry *) lbl_802FCB48;
    Entry *q;
    s32 i;
    for (i = 0; i < 0x10; i++) {
        if ((s32) p->state == 2) {
            (*p).timer -= arg0;
            if (p->timer <= 0) { p->f04 = p->reset; p->state = 1; }
            else { p->f04 = p->rate * (f32)arg0 + p->f04; }
        }
        q = p + 1;
        if ((s32) *(u8 *)((u8 *)p + 0x2C) == 2) {
            q->timer -= arg0;
            if (q->timer <= 0) { q->f04 = q->reset; q->state = 1; }
            else { q->f04 = q->rate * (f32)arg0 + q->f04; }
        }
        p = q + 1;
    }
    return 0;
}
