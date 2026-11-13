#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80160030(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" void *lbl_80386424;
extern "C" s32 lbl_80386428;
extern "C" const f32 lbl_8038A568;

extern "C" void fn_80114CD8(void) {
    s32 var_r31;
    u8 *var_r5;
    u8 *var_r30;
    s32 var_r6;
    u32 *temp_r4;

    var_r30 = (unsigned char *) (lbl_80386424);
    if (!var_r30) {
        goto block_2;
    }
    var_r31 = 0;
    goto loop_8;
block_2:
    if (!(M2C_FIELD(var_r30, u16 *, 0) & 0x8000)) {
    goto loop_11;
    }
    temp_r4 = M2C_FIELD(var_r30, u32 **, 4);
    if (!temp_r4) {
        goto block_7;
    }
    if ((u32) *temp_r4 != (u32) M2C_FIELD(var_r30, u32 *, 8)) {
        goto block_6;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4);
    fn_8003CFD0((u32) &lbl_802B2900, (M2C_UNK)((u32) M2C_FIELD(var_r30, u32 **, 4)) );
block_6:
    M2C_FIELD(var_r30, u16 *, 0) = (u16) (M2C_FIELD(var_r30, u16 *, 0) | 0x2000);
block_7:
    var_r31 += 1;
    var_r30 += 0x40;
loop_8:
    if (var_r31 < (s32) lbl_80386428) {
        goto block_13;
    }
    var_r6 = 0;
    var_r5 = (unsigned char *) (lbl_80386424);
        goto block_7;
block_10:
    M2C_FIELD(var_r5, s16 *, 0) = 0;
    var_r6 += 1;
    M2C_FIELD(var_r5, s16 *, 2) = 0;
    M2C_FIELD(var_r5, s32 *, 4) = 0;
    M2C_FIELD(var_r5, s32 *, 8) = -1;
    M2C_FIELD(var_r5, s16 *, 0xC) = 0;
    M2C_FIELD(var_r5, s16 *, 0xE) = 0;
    M2C_FIELD(var_r5, f32 *, 0x18) = (f32) lbl_8038A568;
    M2C_FIELD(var_r5, f32 *, 0x14) = (f32) lbl_8038A568;
    M2C_FIELD(var_r5, f32 *, 0x10) = (f32) lbl_8038A568;
    M2C_FIELD(var_r5, s32 *, 0x28) = 0;
    M2C_FIELD(var_r5, s32 *, 0x24) = 0;
    M2C_FIELD(var_r5, s32 *, 0x20) = 0;
    M2C_FIELD(var_r5, s16 *, 0x2C) = 0;
    M2C_FIELD(var_r5, s32 *, 0x30) = 0;
    M2C_FIELD(var_r5, s16 *, 0x38) = 0;
    M2C_FIELD(var_r5, f32 *, 0x34) = (f32) lbl_8038A568;
    M2C_FIELD(var_r5, s32 *, 0x3C) = 0;
    var_r5 += 0x40;
loop_11:
    if (var_r6 < (s32) lbl_80386428) {
        goto block_10;
    }
    fn_80160030(a = (s32) lbl_80386424;   /* once, before the first call that uses it */);
    lbl_80386424 = NULL;
    lbl_80386428 = 0;
block_13:
    return;
}
