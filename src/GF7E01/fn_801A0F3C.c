#include "types.h"

extern void fn_8019DBD0();
extern void fn_8019DBB0();

void fn_801A0F3C(u32 *self, u32 *arg) {
u32 *vt;
u32 a;
u32 b;

    self[1] = (u32)arg;
    fn_8019DBD0();
    vt = (u32 *)*arg;
    a = ((u32(*)(u32 *, u32))vt[9])(arg, 1);
    vt = (u32 *)*arg;
    b = ((u32(*)(u32 *, u32))vt[9])(arg, 0);
    self[0x10] = b + a;
    fn_8019DBB0();
    self[6] = self[0x10];
    self[7] = self[0x10];
}
