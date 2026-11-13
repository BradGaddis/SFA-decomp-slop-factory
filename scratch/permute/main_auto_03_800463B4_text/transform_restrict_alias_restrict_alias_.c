#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;

void fn_800463B4(void * __restrict arg0) {
    void *self = arg0;
    M2C_FIELD(self, u8 *, 0x260) = 1;
}

void fn_800463C0(void *self) {
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r4;
    s32 var_r6;

    var_r6 = 0;
    if ((u8) M2C_FIELD(self, u8 *, 0x261) == 0) {
        goto block_2;
    }
    var_r6 = 1;
    goto block_7;
block_2:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 6U) {
        goto block_7;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_5;
    }
    var_r6 = 1;
    goto block_7;
block_5:
    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) {
        goto block_7;
    }
    var_r6 = 1;
block_7:
    temp_r4 = M2C_FIELD(self, s16 *, 0x264);
    M2C_FIELD(self, s16 *, 0x264) = ((temp_r4 < 0) ? 0 : temp_r4) > M2C_FIELD(self, s16 *, 0x26A) ? M2C_FIELD(self, s16 *, 0x26A) : ((temp_r4 < 0) ? 0 : temp_r4);
    temp_r4_2 = M2C_FIELD(self, s16 *, 0x266);
    M2C_FIELD(self, s16 *, 0x266) = ((temp_r4_2 < 0) ? 0 : temp_r4_2) > M2C_FIELD(self, s16 *, 0x26C) ? M2C_FIELD(self, s16 *, 0x26C) : ((temp_r4_2 < 0) ? 0 : temp_r4_2);

    var_r4 = M2C_FIELD(self, s16 *, 0x268);
    M2C_FIELD(self, s16 *, 0x268) = (var_r6 > var_r4 ? var_r6 : var_r4) > M2C_FIELD(self, s16 *, 0x26E) ? M2C_FIELD(self, s16 *, 0x26E) : (var_r6 > var_r4 ? var_r6 : var_r4);

    M2C_FIELD(self, s16 *, 0xEA) = (s16) M2C_FIELD(self, s16 *, 0x268);
    M2C_FIELD(self, s16 *, 0xEC) = (s16) M2C_FIELD(self, s16 *, 0x26E);
    M2C_FIELD(self, s8 *, 0x159) = (s8) (M2C_FIELD(self, s16 *, 0x264) <= 0);
    M2C_FIELD(self, s8 *, 0x15A) = (s8) (M2C_FIELD(self, s16 *, 0x266) <= 0);
}
