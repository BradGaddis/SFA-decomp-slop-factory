#include "types.h"

extern u32 fn_801D946C();

void fn_801D7394(u8 *self, s32 a, u8 *b) {
    s32 *p = (s32 *)(self + 0x950);

    *p += a;
    {
        void (*cb)(u8 *, u8 *, s32 *) = (void (*)(u8 *, u8 *, s32 *))fn_801D946C(self, 0x24);
        if (cb != NULL) {
            cb(self, b, p);
        }
    }
}
