#include "types.h"

extern void fn_80162610(u32);
extern void fn_8009324C(void *, void *, s32, void *, void *, f32);
extern const f32 lbl_14_rodata_A8;

void fn_14_34B0(u8 *self) {
    if (*(f32 *)(self + 0xEC) > lbl_14_rodata_A8) {
        fn_80162610(0);
        fn_8009324C(*(void **)(self + 0xA8), self + 0x40, *(s16 *)(self + 0xC4),
                    *(void **)(self + 0xE8), *(void **)(self + 0xE4),
                    *(f32 *)(self + 0xEC));
    }
}
