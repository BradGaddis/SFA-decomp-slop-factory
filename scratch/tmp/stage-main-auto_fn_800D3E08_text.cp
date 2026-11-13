#include "types.h"



extern "C" M2C_UNK memcpy(void *, void *, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D5E48(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8025ACA0;
__declspec(section ".data") extern M2C_UNK lbl_802D28C0;

extern "C" u32 fn_800D3E08(u32 arg0) {
    u32 *temp_r3;
    u32 *temp_r3_2;
    u32 var_r0;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 var_r4;
    void *temp_r3_3;
    var_r7 * void;
    void *var_r8;

    var_r4 = 0;
    temp_r3_2 = M2C_FIELD(arg0, u32 **, 0x1AC);
    if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(arg0, u32 *, 0x1B0))) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        fn_800D5E48(arg0);
    }
    temp_r3_3 = M2C_FIELD(arg0, void **, 0x6C);
    temp_r0 = M2C_FIELD(temp_r3_3, u8 *, 7);
    if (temp_r0 != 0) {
        var_r7 = (void *)(arg0 + temp_r0 + 0x6C);
    } else {
        var_r7 = (void *) 0;
    }
    temp_r0_2 = M2C_FIELD(temp_r3_3, u8 *, 9);
    if (temp_r0_2 != 0) {
        var_r8 = (void *)(arg0 + temp_r0_2 + 0x6C);
    } else {
        var_r8 = (void *) 0;
    }
    M2C_FIELD(var_r8, s32 *, 0) = (s32) M2C_FIELD(var_r7, s32 *, 0);
    M2C_FIELD(var_r8, s32 *, 4) = (s32) M2C_FIELD(var_r7, s32 *, 4);
    M2C_STRUCT_COPY(var_r8, var_r7, 0x28);
    M2C_FIELD(arg0, M2C_UNK **, 0xE0) = &lbl_8025ACA0;
    M2C_FIELD(arg0, M2C_UNK **, 0xE4) = &lbl_802D28C0;
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) & 0xFFFFFF7F);
    fn_800D5E48(arg0);
    M2C_FIELD(arg0, u32 **, 0x1AC) = (unsigned int *) (NULL);
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x1AC);
    if (temp_r3 != NULL) {
        var_r0 = *temp_r3;
    } else {
        var_r0 = -1U;
    }
    M2C_FIELD(arg0, u32 *, 0x1B0) = var_r0;
    return (u32) temp_r3;
}
