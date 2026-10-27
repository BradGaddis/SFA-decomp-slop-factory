#include "types.h"

M2C_UNK fn_800139B8(void *, void *, M2C_UNK, void *); /* extern */
extern const f32 lbl_803881EC;

void fn_8007AD08(u8 *arg0) {
    void *temp_r3;

    M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, s16 *, 0x15A) = 0;
    M2C_FIELD(arg0, s16 *, 0x15C) = 0;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0;
    temp_r3 = M2C_FIELD(arg0, void **, 0x100);
    if ((temp_r3 != NULL) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) == 0)) {
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), f32 *, 0x88);
        M2C_FIELD(arg0, s16 *, 0x154) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s32 *, 0x90);
        M2C_FIELD(arg0, s16 *, 0x156) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s32 *, 0x94);
        M2C_FIELD(arg0, s16 *, 0x158) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s32 *, 0x98);
        M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s32 *, 0x90);
        M2C_FIELD(arg0, s16 *, 0x1E2) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s32 *, 0x94);
        M2C_FIELD(arg0, s16 *, 0x1E4) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s32 *, 0x98);
    }
    M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) M2C_FIELD(arg0, s16 *, 0x154);
    M2C_FIELD(arg0, s16 *, 0x1E2) = (s16) M2C_FIELD(arg0, s16 *, 0x156);
    M2C_FIELD(arg0, s16 *, 0x1E4) = (s16) M2C_FIELD(arg0, s16 *, 0x158);
    fn_800139B8(arg0 + 0x274, arg0 + 0x154, 4, arg0 + 0x13C);
}
