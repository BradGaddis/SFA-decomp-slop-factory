#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_800AC964();

extern "C" void fn_800AC9B8();
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" u32 lbl_80386070;
extern "C" const f32 lbl_80388F70;
extern "C" const f32 lbl_80388F74;
extern "C" const f32 lbl_80388F78;
extern "C" const f32 lbl_80388F7C;

extern "C" u32 fn_800AC854(u32 arg0) {
    u32 temp_r3;
    u32 b0;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1, 0x400U);
    if (!(temp_r3 != 0)) {
        return temp_r3;
    }
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_800AC9B8);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_800AC964);
        M2C_FIELD(temp_r3, s8 *, 0x3C) = 1;
        M2C_FIELD(temp_r3, s8 *, 0x3D) = 1;
        M2C_FIELD(temp_r3, s8 *, 0x3E) = 1;
        M2C_FIELD(temp_r3, s8 *, 0x3F) = 1;
        M2C_FIELD(temp_r3, s32 *, 0x1CC) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x1C8) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x1C4) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x15C) = 1;
        M2C_FIELD(temp_r3, s8 *, 0xE5) = 1;
        M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_80388F70;
        M2C_FIELD(temp_r3, s8 *, 0xE9) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xE5) = 1;
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) lbl_80388F74;
        M2C_FIELD(temp_r3, s32 *, 0x15C) = 1;
        M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) lbl_80388F78;
        M2C_FIELD(temp_r3, f32 *, 0x174) = (f32) lbl_80388F78;
        M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) lbl_80388F7C;
        M2C_FIELD(temp_r3, f32 *, 0x180) = (f32) lbl_80388F78;
        M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) lbl_80388F70;
        M2C_FIELD(temp_r3, f32 *, 0x188) = (f32) lbl_80388F78;
        M2C_FIELD(temp_r3, f32 *, 0x190) = (f32) lbl_80388F78;
        M2C_FIELD(temp_r3, f32 *, 0x194) = (f32) lbl_80388F7C;
        M2C_FIELD(temp_r3, f32 *, 0x198) = (f32) lbl_80388F7C;
        M2C_FIELD(temp_r3, s32 *, 0x19C) = 0xC0000;
        M2C_FIELD(temp_r3, f32 *, 0x1BC) = (f32) lbl_80388F70;
        M2C_FIELD(temp_r3, u32 *, 0xA0) = fn_8003D1D4((u32) &lbl_802B2900, 0U, -1, 0x400U);
        *((s32 *) &lbl_80386070) = temp_r3;
}
