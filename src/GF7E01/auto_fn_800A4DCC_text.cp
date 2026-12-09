#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" f32 fn_80076554(s32, f32, f32);

extern "C" const f32 lbl_80385B00;
extern "C" const f32 lbl_80385B08;
extern "C" const f32 lbl_80388C38;
extern "C" const f32 lbl_80388C44;

extern "C" void fn_800A4DCC(u8 *arg0) {
    f32 t;

    M2C_FIELD(arg0, f32 *, 0x84) = fn_80076554(0, M2C_FIELD(arg0, f32 *, 0x80),
                                              M2C_FIELD(arg0, f32 *, 0x88));
    switch (M2C_FIELD(arg0, u32 *, 0xC8)) {
    case 0:
        M2C_FIELD(arg0, s32 *, 0xD8) =
            (s32) (((f32) M2C_FIELD(arg0, s32 *, 0xE0) * lbl_80385B00) +
                   (f32) M2C_FIELD(arg0, s32 *, 0xD8));
        if ((s32) M2C_FIELD(arg0, s32 *, 0xD8) > 0x1555) {
            M2C_FIELD(arg0, u32 *, 0xC8) = M2C_FIELD(arg0, u32 *, 0xC8) + 1;
            M2C_FIELD(arg0, f32 *, 0xCC) = lbl_80388C38;
        }
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0xD8);
        break;
    case 1:
        t = M2C_FIELD(arg0, f32 *, 0xCC) + lbl_80385B08;
        M2C_FIELD(arg0, f32 *, 0xCC) = t;
        if (t > lbl_80388C44) {
            M2C_FIELD(arg0, u32 *, 0xC8) = M2C_FIELD(arg0, u32 *, 0xC8) + 1;
        }
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0xD4) =
            (s32) (((f32) M2C_FIELD(arg0, s32 *, 0xE0) * lbl_80385B00) +
                   (f32) M2C_FIELD(arg0, s32 *, 0xD4));
        if ((s32) M2C_FIELD(arg0, s32 *, 0xD4) > 0x1555) {
            M2C_FIELD(arg0, u32 *, 0xC8) = M2C_FIELD(arg0, u32 *, 0xC8) + 1;
            M2C_FIELD(arg0, f32 *, 0xCC) = lbl_80388C38;
        }
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
        break;
    case 3:
        t = M2C_FIELD(arg0, f32 *, 0xCC) + lbl_80385B08;
        M2C_FIELD(arg0, f32 *, 0xCC) = t;
        if (t > lbl_80388C44) {
            M2C_FIELD(arg0, u32 *, 0xC8) = M2C_FIELD(arg0, u32 *, 0xC8) + 1;
        }
        break;
    case 4:
        M2C_FIELD(arg0, s32 *, 0xD8) =
            (s32) -(((f32) M2C_FIELD(arg0, s32 *, 0xE0) * lbl_80385B00) -
                    (f32) M2C_FIELD(arg0, s32 *, 0xD8));
        if ((s32) M2C_FIELD(arg0, s32 *, 0xD8) < -0x1555) {
            M2C_FIELD(arg0, u32 *, 0xC8) = M2C_FIELD(arg0, u32 *, 0xC8) + 1;
            M2C_FIELD(arg0, f32 *, 0xCC) = lbl_80388C38;
        }
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0xD8);
        break;
    case 5:
        t = M2C_FIELD(arg0, f32 *, 0xCC) + lbl_80385B08;
        M2C_FIELD(arg0, f32 *, 0xCC) = t;
        if (t > lbl_80388C44) {
            M2C_FIELD(arg0, u32 *, 0xC8) = M2C_FIELD(arg0, u32 *, 0xC8) + 1;
        }
        break;
    case 6:
        M2C_FIELD(arg0, s32 *, 0xD4) =
            (s32) -(((f32) M2C_FIELD(arg0, s32 *, 0xE0) * lbl_80385B00) -
                    (f32) M2C_FIELD(arg0, s32 *, 0xD4));
        if ((s32) M2C_FIELD(arg0, s32 *, 0xD4) < -0x1555) {
            M2C_FIELD(arg0, u32 *, 0xC8) = M2C_FIELD(arg0, u32 *, 0xC8) + 1;
            M2C_FIELD(arg0, f32 *, 0xCC) = lbl_80388C38;
        }
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
        break;
    case 7:
        t = M2C_FIELD(arg0, f32 *, 0xCC) + lbl_80385B08;
        M2C_FIELD(arg0, f32 *, 0xCC) = t;
        if (t > lbl_80388C44) {
            M2C_FIELD(arg0, u32 *, 0xC8) = 0;
        }
        break;
    }
}