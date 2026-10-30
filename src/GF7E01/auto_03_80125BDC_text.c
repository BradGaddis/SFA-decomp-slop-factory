#include "types.h"

typedef struct { u8 pad[0x30]; f32 x; f32 y; } S;

void fn_80125BDC(S* p) {
    if (p == NULL) return;
    p->x -= p->y;
    if (p->x < 0.0f) p->x = 0.0f;
}
