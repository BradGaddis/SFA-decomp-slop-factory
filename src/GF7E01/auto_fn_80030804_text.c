#include "types.h"

M2C_UNK fn_80042DE4(u8, void *, f32);               /* extern */
s32 fn_80091A44(u8, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32); /* extern */
M2C_UNK fn_800CA5C4(void *, M2C_UNK);               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_803871EC;
extern const f32 lbl_80387200;

s32 fn_80030804(void *arg0) {
    u8 temp_r0;

    fn_80042DE4(M2C_FIELD(arg0, u8 *, 0xE6), arg0, lbl_80387200);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0xE6);
    if (temp_r0 < 4U) {
        M2C_FIELD(arg0, u8 *, 0x307) = (u8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r0 * 7)), u8 *, 0x120);
        M2C_FIELD(arg0, u8 *, 0x308) = (u8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 7)), u8 *, 0x123);
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x318) == -1) {
        M2C_FIELD(arg0, s32 *, 0x318) = fn_80091A44(M2C_FIELD(arg0, u8 *, 0xE6), 7, 0, 0, 0, lbl_80387200, lbl_803871EC);
    }
    fn_800CA5C4(arg0, 2);
    return 0;
}
