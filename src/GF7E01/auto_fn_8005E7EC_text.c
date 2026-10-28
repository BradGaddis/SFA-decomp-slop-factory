#include "types.h"
extern u32 fn_8005E890();
extern void fn_8005E8BC(void *);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80387CEC;
extern const f32 lbl_80387CF4;
extern u32 fn_8003D1D4();
extern f32 fn_8015F068();
extern f32 fn_8015EFD0();

void fn_8005E7EC(u32 arg0) {
    u32 temp_r31;
    s32 temp_r30;

    temp_r31 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x48U);
    if (temp_r31 != 0) {
        M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80387CEC;
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) lbl_80387CEC;
        temp_r30 = (s32) lbl_80387CEC;
        M2C_FIELD(temp_r31, f32 *, 0x40) = (f32) (lbl_80387CF4 * fn_8015F068(temp_r30));
        M2C_FIELD(temp_r31, f32 *, 0x44) = (f32) (lbl_80387CF4 * fn_8015EFD0(temp_r30));
        M2C_FIELD(temp_r31, void (**)(void *), 0x20) = fn_8005E8BC;
        M2C_FIELD(temp_r31, u32 *, 0x28) = (u32) fn_8005E890;
    }
}
