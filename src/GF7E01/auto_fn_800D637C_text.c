#include "types.h"

M2C_UNK fn_800D5E48(void *);                        /* extern */

void fn_800D637C(u8 *arg0, void *arg1) {
    void *temp_r5;

    if (arg1 != NULL) {
        temp_r5 = arg0 + M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 0xA);
        M2C_FIELD(temp_r5, f32 *, 0x6C) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r5, f32 *, 0x70) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r5, f32 *, 0x74) = (f32) M2C_FIELD(arg1, f32 *, 8);
        fn_800D5E48(arg0);
    }
}
