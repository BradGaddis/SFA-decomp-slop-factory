#include "types.h"

M2C_UNK fn_80091020(s16, f32);                      /* extern */
M2C_UNK fn_800D31D8(void *, M2C_UNK, f32);          /* extern */
extern const f32 lbl_80388178;
extern f32 lbl_803881A0;

void fn_80078A00(u8 *arg0) {
    void *temp_r4;

    fn_80091020(M2C_FIELD(arg0, s16 *, 0x134), lbl_80388178);
    fn_80091020(M2C_FIELD(arg0, s16 *, 0x136), lbl_80388178);
    fn_800D31D8(arg0 + 0x12C, 1, lbl_803881A0);
    temp_r4 = M2C_FIELD(arg0, void **, 0x38);
    if ((u32) (M2C_FIELD(temp_r4, s32 *, 0) + 0x10000) != 0xFFFFU) {
        M2C_FIELD(temp_r4, s32 *, 0x104) = 0;
    }
}
