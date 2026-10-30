#include "types.h"

extern void fn_8015D214(void *);
extern void fn_801621B0(void *, f32);
extern const f32 lbl_16_rodata_244;

void fn_16_217C(u8 *self) {
    fn_8015D214(self + 0x40);
    fn_801621B0(*(void **)(self + 0xA8), lbl_16_rodata_244);
}
