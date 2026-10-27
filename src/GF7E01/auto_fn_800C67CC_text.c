#include "types.h"

extern void *memcpy(void *, const void *, u32);

void *fn_800C67CC(u8 *arg0, void *arg1) {
    void *r = memcpy(arg0 + 0x68, arg1, 0x1C);
    arg0[0x48] = 1;
    return r;
}
