#include "types.h"

extern const f32 lbl_80385B08;
extern const f32 lbl_80387CD0;
extern const f32 lbl_80387CE0;
extern void *memcpy(void *, const void *, u32);

void fn_8005E394(u8 *a, s16 v, f32 f) {
    if (a == 0) {
        return;
    }
    if (lbl_80385B08 < f) {
        memcpy(a + 0x1C, a + 0x10, 0xC);
        *(s16 *)(a + 8) = v;
        *(f32 *)(a + 0xC) = lbl_80387CD0;
        *(f32 *)(a + 0x28) = lbl_80387CE0;
        *(f32 *)(a + 0x2C) = f;
        return;
    }
    if (a == 0) {
        return;
    }
    *(s16 *)(a + 8) = v;
    *(f32 *)(a + 0xC) = lbl_80387CD0;
    *(f32 *)(a + 0x28) = lbl_80387CD0;
}
