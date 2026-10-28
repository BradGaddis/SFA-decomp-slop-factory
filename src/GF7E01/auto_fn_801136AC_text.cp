#include "types.h"

extern "C" __declspec(section ".data") M2C_UNK lbl_802B2900;
extern "C" u32 lbl_80386418;
extern "C" const f32 lbl_8038A4D8;
extern "C" const f32 lbl_8038A4DC;

extern "C" u32 fn_8003D1D4(u32, u32, s32, u32);
extern "C" void fn_80020288(u32, u32);
extern "C" void fn_80113B30();
extern "C" void fn_8011374C();

extern "C" void fn_801136AC(u32 arg0) {
    u32 temp_r31;

    temp_r31 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1, 0xD0U);
    if (temp_r31 != 0) {
        fn_80020288(temp_r31, 0U);
        M2C_FIELD(temp_r31, void (**)(), 0x20) = fn_80113B30;
        M2C_FIELD(temp_r31, void (**)(), 0x2C) = fn_8011374C;
        M2C_FIELD(temp_r31, void (**)(), 0x28) = fn_8011374C;
        M2C_FIELD(temp_r31, u16 *, 6) = M2C_FIELD(temp_r31, u16 *, 6) | 1;
        lbl_80386418 = temp_r31;
        M2C_FIELD(temp_r31, f32 *, 0xA8) = lbl_8038A4D8;
        M2C_FIELD(temp_r31, f32 *, 0xB0) = lbl_8038A4D8;
        M2C_FIELD(temp_r31, f32 *, 0xB4) = lbl_8038A4DC;
        M2C_FIELD(temp_r31, f32 *, 0xB8) = lbl_8038A4DC;
        M2C_FIELD(temp_r31, f32 *, 0xBC) = lbl_8038A4D8;
        M2C_FIELD(temp_r31, f32 *, 0xC0) = lbl_8038A4D8;
        M2C_FIELD(temp_r31, u32 *, 0x9C) = 0;
    }
}
