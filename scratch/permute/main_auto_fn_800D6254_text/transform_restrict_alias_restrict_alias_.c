#include "types.h"

void fn_800D5E48();

static inline u8 *slot_base(u8 *self) {
    u8 n = *(u8 *)((u8 *)*(void **)(self + 0x6C) + 9);
    if (n != 0) {
        return &self[n + 0x6C];
    }
    return 0;
}

void fn_800D6254(u8 * __restrict self, u8 * __restrict arg1) {
    u8 *self_ = self;
    u8 *base;
    f32 *src;
    f32 *t;
    s32 i;
    s32 n;

    if (arg1 != 0) {
        src = (f32 *)arg1;
        i = 0;
        for (n = 0; n < 3; n++) {
            base = slot_base(self_);
            t = src + 1;
            *(f32 *)((u32)i + (u32)base) = src[0];
            base = slot_base(self_);
            *(f32 *)((u8 *)((u32)i + (u32)base) + 4) = *t++;
            base = slot_base(self_);
            *(f32 *)((u8 *)((u32)i + (u32)base) + 8) = *t++;
            src += 3;
            i += 0xC;
        }
        fn_800D5E48();
    }
}
