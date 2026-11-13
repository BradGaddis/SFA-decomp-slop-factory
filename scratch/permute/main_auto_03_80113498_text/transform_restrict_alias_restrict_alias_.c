#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025F500;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A4B4;
extern const f32 lbl_8038A4B8;
extern const f32 lbl_8038A4BC;
extern f32 lbl_8038A4C8;
extern f32 lbl_8038A4CC;
extern const f32 lbl_8038A4D0;
extern const f32 lbl_8038A4D4;

void fn_80113498(void * __restrict arg0) {
    void *self = arg0;
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f3;
    s32 temp_r0;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) != 5) {
        goto block_32;
    }
    if ((s32) M2C_FIELD(self, s32 *, 0x34) == 0) {
        goto block_4;
    }
    M2C_FIELD(self, f32 *, 0x180) = (f32) (M2C_FIELD(self, f32 *, 0x180) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(self, f32 *, 0x180) != lbl_8038A4C8) {
        goto block_4;
    }
    M2C_FIELD(self, s32 *, 0x34) = 0;
block_4:
    temp_f1 = M2C_FIELD(self, f32 *, 0x180);
    if (!(temp_f1 < lbl_8038A4CC)) {
        goto block_6;
    }
    M2C_FIELD(self, f32 *, 0x198) = (f32) (lbl_8038A4D0 * temp_f1);
block_6:
    if ((s32) M2C_FIELD(self, s32 *, 0x38) == (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xA)) {
        goto block_11;
    }
    if ((s32) M2C_FIELD(self, s32 *, 0x34) == 0) {
        goto block_9;
    }
    M2C_FIELD(self, s32 *, 0x34) = 2;
    goto block_10;
block_9:
    M2C_FIELD(self, s32 *, 0x34) = 1;
block_10:
    M2C_FIELD(self, s32 *, 0x3C) = (s32) *((u8 *)&lbl_8025F500 + ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xA) * 4));
block_11:
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_17;
    }
    if (temp_r0 >= 2) {
        goto block_18;
    }
    if (temp_r0 >= 1) {
        goto block_16;
    }
    goto block_18;
block_16:
    M2C_FIELD(self, f32 *, 0x18C) = (f32) lbl_8038A4C8;
block_17:
    M2C_FIELD(self, f32 *, 0x180) = (f32) lbl_8038A4D4;
    M2C_FIELD(self, s32 *, 0x184) = 0;
    M2C_FIELD(self, s32 *, 0x188) = 0;
    M2C_FIELD(self, f32 *, 0x7C) = (f32) lbl_8038A4B4;
    M2C_FIELD(self, f32 *, 0xCC) = (f32) lbl_8038A4B8;
    M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_8038A4BC;
    M2C_FIELD(self, f32 *, 0x16C) = (f32) lbl_8038A4BC;
    M2C_FIELD(self, f32 *, 0x198) = (f32) lbl_8038A4B8;
    M2C_FIELD(self, s32 *, 0x34) = 3;
block_18:
    M2C_FIELD(self, s32 *, 0x38) = (s32) (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xA);
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_32;
    }
    if ((s32) M2C_FIELD(self, s32 *, 0x34) == 0) {
        goto block_32;
    }
    if ((s32) M2C_FIELD(self, s32 *, 0x184) >= 2) {
        goto block_25;
    }
    M2C_FIELD(self, f32 *, 0x18C) = (f32) ((lbl_8038A4D0 * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x18C));
    if (!(M2C_FIELD(self, f32 *, 0x18C) > lbl_8038A4B8)) {
        goto block_26;
    }
    M2C_FIELD(self, s32 *, 0x184) = (s32) (M2C_FIELD(self, s32 *, 0x184) + 1);
    M2C_FIELD(self, s32 *, 0x188) = (s32) (M2C_FIELD(self, s32 *, 0x188) + 1);
    M2C_FIELD(self, f32 *, 0x190) = (f32) lbl_8038A4B8;
    M2C_FIELD(self, f32 *, 0x194) = (f32) lbl_8038A4BC;
    if ((s32) M2C_FIELD(self, s32 *, 0x184) < 2) {
        goto block_24;
    }
    M2C_FIELD(self, f32 *, 0x18C) = (f32) lbl_8038A4B8;
    M2C_FIELD(self, f32 *, 0x190) = (f32) lbl_8038A4B8;
    M2C_FIELD(self, s32 *, 0x188) = 0;
    M2C_FIELD(self, f32 *, 0x194) = (f32) lbl_8038A4BC;
    goto block_26;
block_24:
    M2C_FIELD(self, f32 *, 0x18C) = (f32) lbl_8038A4C8;
    goto block_26;
block_25:
    M2C_FIELD(self, f32 *, 0x18C) = (f32) lbl_8038A4B8;
block_26:
    if ((s32) M2C_FIELD(self, s32 *, 0x188) != 1) {
        goto block_32;
    }
    var_f3 = lbl_8038A4C8;
    M2C_FIELD(self, f32 *, 0x190) = (f32) ((lbl_8038A4D0 * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x190));
    M2C_FIELD(self, f32 *, 0x194) = (f32) -((lbl_8038A4D0 * lbl_80385B08) - M2C_FIELD(self, f32 *, 0x194));
    temp_f0 = M2C_FIELD(self, f32 *, 0x194);
    if (!(temp_f0 < var_f3)) {
        goto block_29;
    }
    goto block_30;
block_29:
    var_f3 = temp_f0;
block_30:
    M2C_FIELD(self, f32 *, 0x194) = var_f3;
    return;
block_32:
    return;
}
