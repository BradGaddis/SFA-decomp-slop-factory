#include "types.h"

f32 fn_8003C8C4(f32);
M2C_UNK fn_80160D18(M2C_UNK, f32, f32);
extern const f32 lbl_80385B08;
extern const f32 lbl_80387CEC;

void fn_8005E8BC(void *arg0) {
    if (M2C_FIELD(arg0, f32 *, 0x40) > lbl_80387CEC) {
        M2C_FIELD(arg0, f32 *, 0x38) = fn_8003C8C4(M2C_FIELD(arg0, f32 *, 0x38) + (lbl_80385B08 / M2C_FIELD(arg0, f32 *, 0x40)));
    }
    if (M2C_FIELD(arg0, f32 *, 0x44) > lbl_80387CEC) {
        M2C_FIELD(arg0, f32 *, 0x3C) = fn_8003C8C4(M2C_FIELD(arg0, f32 *, 0x3C) + (lbl_80385B08 / M2C_FIELD(arg0, f32 *, 0x44)));
    }
    fn_80160D18(1, M2C_FIELD(arg0, f32 *, 0x38), M2C_FIELD(arg0, f32 *, 0x3C));
}
