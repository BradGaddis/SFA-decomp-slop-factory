#include "types.h"

extern const f32 lbl_80387540;
extern void fn_8003B898(void *, void *, void *, f32, u32);
extern void fn_8003BAB4(void *, void *, void *, f32, u32);
extern f32 fn_8003C180(f32, f32, f32, u32);

void fn_80040BC0(void *arg0, u32 arg1) {
    if (arg1 != 0 || M2C_FIELD(arg0, f32 *, 0x60) < lbl_80387540) {
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) + M2C_FIELD(arg0, f32 *, 0x64));
        M2C_FIELD(arg0, f32 *, 0x60) = (M2C_FIELD(arg0, f32 *, 0x60) > lbl_80387540) ? lbl_80387540 : M2C_FIELD(arg0, f32 *, 0x60);
        fn_8003B898(arg0, (u8 *) arg0 + 0x40, (u8 *) arg0 + 0x20, M2C_FIELD(arg0, f32 *, 0x60), M2C_FIELD(arg0, u32 *, 0x68));
        fn_8003BAB4((u8 *) arg0 + 0xC, (u8 *) arg0 + 0x4C, (u8 *) arg0 + 0x2C, M2C_FIELD(arg0, f32 *, 0x60), M2C_FIELD(arg0, u32 *, 0x68));
        M2C_FIELD(arg0, f32 *, 0x18) = fn_8003C180(M2C_FIELD(arg0, f32 *, 0x58), M2C_FIELD(arg0, f32 *, 0x38), M2C_FIELD(arg0, f32 *, 0x60), M2C_FIELD(arg0, u32 *, 0x68));
        M2C_FIELD(arg0, f32 *, 0x1C) = fn_8003C180(M2C_FIELD(arg0, f32 *, 0x5C), M2C_FIELD(arg0, f32 *, 0x3C), M2C_FIELD(arg0, f32 *, 0x60), M2C_FIELD(arg0, u32 *, 0x68));
    }
}
