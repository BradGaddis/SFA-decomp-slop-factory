#include "types.h"

M2C_UNK fn_800A08EC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK fn_80160030(u32);                           /* extern */
extern const f32 lbl_803891CC;

void fn_800C5750(void *arg0) {
    u32 temp_r3;

    fn_800A08EC(0, 0, 0, 0, lbl_803891CC);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x3C);
    if (temp_r3 != 0U) {
        fn_80160030(temp_r3);
        M2C_FIELD(arg0, u32 *, 0x3C) = 0U;
    }
}
