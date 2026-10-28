#include "types.h"

typedef struct { u8 pad[0x1C]; u32 x; } S20;

extern S20 lbl_802FCB48[];

u32 fn_80189F9C(u32 arg0) {
    S20 *s;
    u32 v;

    s = &lbl_802FCB48[arg0];
    v = s->x;
    s->x = 0;
    return v;
}
