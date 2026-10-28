#include "types.h"

extern u64 fn_801EFD94(u64, u32, u32);

void fn_801DC838(u8 *self, u32 *m) {
    if (*(s32 *)(self + 0x0C) != 0) {
        return;
    }
    *(u64 *)(self + 0x128) += fn_801EFD94(*(u64 *)(self + 0x130) * *(u64 *)m,
                                          m[2], m[3]);
}
