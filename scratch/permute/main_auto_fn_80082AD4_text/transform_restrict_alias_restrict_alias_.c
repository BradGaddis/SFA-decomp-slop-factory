#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
extern const f32 lbl_80388338;

void fn_80082AD4(u8 * __restrict arg0) {
    u8 *self = arg0;
    s16 temp_r31;
    s16 temp_r5;
    s32 temp_r4;
    u8 temp_r29;
    u8 temp_r3;
    void *temp_r3_2;

    temp_r3 = M2C_FIELD(self, u8 *, 0x11D);
    if ((s8) temp_r3 != 0) {
        M2C_FIELD(self, u8 *, 0x134) = temp_r3;
    }
    temp_r3_2 = M2C_FIELD(self, void **, 0x32C);
    temp_r5 = M2C_FIELD(temp_r3_2, s16 *, 6);
    if (temp_r5 == 2) {
        temp_r29 = M2C_FIELD(self, u8 *, 0x200);
        temp_r31 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(self, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if (temp_r31 != 1) {
            temp_r4 = (s8) temp_r29 + 0x21;
            if (temp_r5 != temp_r4) {
                fn_80094B80((u32) temp_r3_2, (u32) temp_r4, (u32) temp_r5, __fres(lbl_80388338));
                if (temp_r31 == 0) {
                    fn_80094B80((u32) (self + 0x330), (s8) temp_r29 + 0x21, __fres(lbl_80388338));
                }
            }
        }
        M2C_FIELD(self, u8 *, 0x1FE) = 1U;
        M2C_FIELD(self, s8 *, 0x1FF) = 2;
        M2C_FIELD(self, s8 *, 0x367) = 0;
    }
}
