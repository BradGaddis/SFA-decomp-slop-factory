#include "types.h"

extern void fn_80091020(void *, f32);
extern const f32 lbl_17_rodata_134;

void fn_17_5528(u8 *p) {
    fn_80091020(*(void **)(p + 0x48), lbl_17_rodata_134);
    fn_80091020(*(void **)(p + 0x4C), lbl_17_rodata_134);
}
