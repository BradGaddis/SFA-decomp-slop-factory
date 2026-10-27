#include "types.h"

extern f32 lbl_80385B08;
extern const f32 lbl_80386EFC;
extern f32 lbl_80386F08;

void fn_8001FDE0(void *arg0) {
    f32 temp_f3;

    if (M2C_FIELD(arg0, u8 *, 5) & 0x20) {
        temp_f3 = M2C_FIELD(arg0, f32 *, 0xE8);
        if (temp_f3 > lbl_80386EFC) {
            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) -((lbl_80386F08 * lbl_80385B08) - temp_f3);
            if (M2C_FIELD(arg0, f32 *, 0xE8) < lbl_80386EFC) {
                M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_80386EFC;
            }
        }
    }
}
