#include "types.h"

extern const f32 lbl_12_rodata_8E0[];
extern void fn_12_14254(void);
extern void fn_80123490(u32, u32, void (*)(void), u32, u32, f32);

void fn_12_14218(u32 a, u32 b) {
    fn_80123490(a, b, fn_12_14254, 0x40, 0, lbl_12_rodata_8E0[0]);
}
