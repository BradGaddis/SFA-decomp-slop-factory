#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_80386F38;
extern const f32 lbl_80386F3C;
extern const f32 lbl_80386F40;
extern const f32 lbl_80386F44;
extern const f32 lbl_80386F48;

void fn_8002088C(void) {
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x184) = 0;
}

u32 fn_800208A0(u32 arg0, u32 arg1, u32 arg2) {
    if ((s32) arg2 == 0x87) {
        M2C_FIELD(arg1, f32 *, 0) = (f32) lbl_80386F38;
        M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_80386F3C;
        M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_80386F40;
        return arg0;
    }
    if ((s32) arg2 == 0x89) {
        M2C_FIELD(arg1, f32 *, 0) = (f32) lbl_80386F38;
        M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_80386F44;
        M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_80386F48;
        return arg0;
    }
    M2C_FIELD(arg1, f32 *, 0) = (f32) lbl_80386F38;
    M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_80386F38;
    M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_80386F38;
    return arg0;
}
