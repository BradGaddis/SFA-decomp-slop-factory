#include "types.h"

typedef struct {
    u8 pad[0x1F];
    s8 v;
} T;

extern T lbl_802995E0;
extern void *fn_8001CCE0(u32);

void fn_80011760(void) {
    s32 *p = (s32 *) fn_8001CCE0(0U);
    p[2] = lbl_802995E0.v;
}
