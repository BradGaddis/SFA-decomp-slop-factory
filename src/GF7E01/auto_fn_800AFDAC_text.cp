#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" void fn_8015D840(f32, f32, f32);
extern "C" M2C_UNK fn_8015F49C(M2C_UNK, M2C_UNK);
extern "C" void fn_8017A544(M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 memcpy(M2C_UNK, M2C_UNK, M2C_UNK);                      /* extern */
extern "C" void *lbl_80386070;
extern "C" const f32 lbl_80388F78;

extern "C" u32 fn_800AFDAC(u32 arg0, u32 arg1) {
    f32 temp_f31;
    s32 temp_r28_2;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r29_3;
    s32 var_r29_4;
    s32 var_r30;
    s32 var_r31_2;
    void *temp_r28;
    void *temp_r3;
    u8 *var_r31;
    void *var_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x94);
    temp_r28 = M2C_FIELD(temp_r3, void **, 0xC);
    var_r30 = M2C_FIELD(temp_r3, s32 *, 8);
    if ((s32) M2C_FIELD(arg1, s32 *, 0) != 0x64A) {
        goto block_4;
    }
    temp_f31 = lbl_80388F78;
    var_r31 = (unsigned char *) (temp_r28);
    var_r29 = 0;
loop_2:
    fn_8015D840(M2C_FIELD(var_r31, f32 *, 0), M2C_FIELD(var_r31, f32 *, 4),
                M2C_FIELD(var_r31, f32 *, 8));
    M2C_FIELD(var_r31, f32 *, 8) = temp_f31;
    var_r29 += 2;
    M2C_FIELD(var_r31, f32 *, 4) = temp_f31;
    M2C_FIELD(var_r31, f32 *, 0) = temp_f31;
    var_r31 += 0x40;
    if (var_r29 < 4) {
        goto loop_2;
    }
    goto block_10;
block_4:
    if (M2C_FIELD(lbl_80386070, s32 *, 0x220) & 0x100) {
        goto block_7;
    }
    var_r29_2 = 0;
loop_6:
    fn_8015F49C(0, var_r29_2 + 0x12);
    var_r29_2 += 1;
    if (var_r29_2 < 3) {
        goto loop_6;
    }
block_7:
    var_r29_3 = 0;
    var_r31 = (unsigned char *) (temp_r28);
loop_8:
    fn_8015D840(M2C_FIELD(var_r31, f32 *, 0), M2C_FIELD(var_r31, f32 *, 4),
                M2C_FIELD(var_r31, f32 *, 8));
    var_r29_3 += 4;
    var_r31 += 0x80;
    if (var_r29_3 < 6) {
        goto loop_8;
    }
    M2C_FIELD(temp_r28, f32 *, 8) = (f32) lbl_80388F78;
    M2C_FIELD(temp_r28, f32 *, 4) = (f32) lbl_80388F78;
    M2C_FIELD(temp_r28, f32 *, 0) = (f32) lbl_80388F78;
    M2C_FIELD(temp_r28, f32 *, 0x48) = (f32) lbl_80388F78;
    M2C_FIELD(temp_r28, f32 *, 0x44) = (f32) lbl_80388F78;
    M2C_FIELD(temp_r28, f32 *, 0x40) = (f32) lbl_80388F78;
    M2C_FIELD(temp_r28, f32 *, 0x88) = (f32) lbl_80388F78;
    M2C_FIELD(temp_r28, f32 *, 0x84) = (f32) lbl_80388F78;
    M2C_FIELD(temp_r28, f32 *, 0x80) = (f32) lbl_80388F78;
block_10:
    fn_8017A544(var_r30, (s32) temp_r28, arg1 + 0x14);
    var_r3 = M2C_FIELD(arg1, void **, 0x14);
    var_r31_2 = var_r30;
    var_r29_4 = 0;
    temp_r28_2 = (s32) M2C_FIELD(var_r3, u16 *, 2) >> 1;
    goto loop_12;
block_11:
    var_r3 = (void *) (memcpy(var_r30, var_r31_2 + 0x40, 0x40));
    var_r31_2 += 0x80;
    var_r30 += 0x40;
    var_r29_4 += 1;
loop_12:
    if (var_r29_4 < temp_r28_2) {
        goto block_11;
    }
    return (u32) var_r3;
}
