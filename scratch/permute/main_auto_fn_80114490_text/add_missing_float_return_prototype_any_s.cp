#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001A884(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CE84(M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800C53EC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800C54D8();
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);
extern "C" M2C_UNK fn_80160030(M2C_UNK);
extern "C" M2C_UNK fn_80194654(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80194930(M2C_UNK);
extern "C" M2C_UNK fn_801952E4(M2C_UNK);
extern "C" M2C_UNK fn_801F7320(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80215A58;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802DD350;
extern "C" u8 lbl_80386148;
extern "C" u32 lbl_80386424;
extern "C" s32 lbl_80386428;
extern "C" const f32 lbl_8038A568;

    extern M2C_UNK fn_80114788;
extern "C" u32 fn_80114490(u32 arg0) {
    M2C_UNK *var_r3;
    s32 var_r31;
    s32 var_r31_2;
    s32 var_r6;
    s32 var_r6_2;
    u32 *temp_r4;
    u32 temp_r0;
    u32 var_r30;
    u32 var_r3_2;
    u32 var_r5;

    var_r3 = &lbl_80215A58;
    if ((s8) arg0 == 0xF) {
        goto block_12;
    }
    if ((s8) arg0 >= 0xF) {
        goto block_8;
    }
    if ((s8) arg0 == 1) {
        goto block_42;
    }
    if ((s8) arg0 >= 1) {
        goto block_6;
    }
    if ((s8) arg0 >= 0) {
        goto block_10;
    }
    return (u32) &lbl_80215A58;
block_6:
    if ((s8) arg0 >= 3) {
        goto block_42;
    }
    goto block_11;
block_8:
    if ((s8) arg0 == 0x1D) {
        goto block_13;
    }
    return (u32) &lbl_80215A58;
block_10:
    fn_801F7320((u32) &lbl_802DD350, (M2C_UNK)((void *)(M2C_UNK)((u32) &lbl_80215A58)) );
    goto block_15;
block_11:
    fn_801F7320((u32) &lbl_802DD350, (M2C_UNK)((u32) ((u8 *)&lbl_80215A58 + 0x10)) );
    goto block_15;
block_12:
    fn_801F7320((u32) &lbl_802DD350, (M2C_UNK)((u32) ((u8 *)&lbl_80215A58 + 0x20)) );
    goto block_15;
block_13:
    fn_801F7320((u32) &lbl_802DD350, (M2C_UNK)((u32) ((u8 *)&lbl_80215A58 + 0x30)) );
block_15:
    *((s32 *) &var_r30) = lbl_80386424;
    if (var_r30 == 0) {
        goto block_28;
    }
    var_r31 = 0;
    goto loop_23;
block_17:
    if (!(M2C_FIELD(var_r30, u16 *, 0) & 0x8000)) {
        goto block_22;
    }
    temp_r4 = M2C_FIELD(var_r30, u32 **, 4);
    if (temp_r4 == NULL) {
        goto block_22;
    }
    if ((u32) *temp_r4 != (u32) M2C_FIELD(var_r30, u32 *, 8)) {
        goto block_21;
    }
    fn_8003CE84((u32) &lbl_802B2900);
    fn_8003CFD0((u32) &lbl_802B2900, (M2C_UNK)((u32) M2C_FIELD(var_r30, u32 **, 4)) );
block_21:
    M2C_FIELD(var_r30, u16 *, 0) = (u16) (M2C_FIELD(var_r30, u16 *, 0) | 0x2000);
block_22:
    var_r31 += 1;
    var_r30 += 0x40;
loop_23:
    if (var_r31 < (s32) lbl_80386428) {
        goto block_17;
    }
    var_r6 = 0;
    *((s32 *) &var_r5) = lbl_80386424;
    goto loop_26;
block_25:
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
loop_26:
    if (var_r6 < (s32) lbl_80386428) {
        goto block_25;
    }
    fn_80160030((s32) lbl_80386424);
    lbl_80386424 = 0;
    lbl_80386428 = 0;
block_28:
    if ((s8) lbl_80386148 == 0) {
        goto block_30;
    }
    var_r31_2 = fn_800C54D8();
    goto block_32;
block_30:
    var_r3 = (int *) (fn_80194654((u32) &lbl_802DD350, 1U, 0U, 3U, 0U));
    if ((int) (u32) var_r3 < 0) {
        goto block_42;
    }
    /* add `extern f32 fn_801952E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r31_2 = fn_801952E4((s32) var_r3) + 0x20;
    fn_80194930((u32) var_r3);
block_32:
    temp_r0 = var_r31_2 + 0x40;
    var_r3_2 = fn_8015FFD4(temp_r0 & 0xFFFFFFC0);
    *((s32 *) &lbl_80386424) = var_r3_2;
    if (var_r3_2 == 0) {
        goto block_37;
    }
    var_r6_2 = 0;
    lbl_80386428 = (s32) (temp_r0 >> 6U);
    goto loop_35;
block_34:
    M2C_FIELD(var_r3_2, s16 *, 0) = 0;
    var_r6_2 += 1;
    M2C_FIELD(var_r3_2, s16 *, 2) = 0;
    M2C_FIELD(var_r3_2, s32 *, 4) = 0;
    M2C_FIELD(var_r3_2, s32 *, 8) = -1;
    M2C_FIELD(var_r3_2, s16 *, 0xC) = 0;
    M2C_FIELD(var_r3_2, s16 *, 0xE) = 0;
    M2C_FIELD(var_r3_2, f32 *, 0x18) = (f32) lbl_8038A568;
    M2C_FIELD(var_r3_2, f32 *, 0x14) = (f32) lbl_8038A568;
    M2C_FIELD(var_r3_2, f32 *, 0x10) = (f32) lbl_8038A568;
    M2C_FIELD(var_r3_2, s32 *, 0x28) = 0;
    M2C_FIELD(var_r3_2, s32 *, 0x24) = 0;
    M2C_FIELD(var_r3_2, s32 *, 0x20) = 0;
    M2C_FIELD(var_r3_2, s16 *, 0x2C) = 0;
    M2C_FIELD(var_r3_2, s32 *, 0x30) = 0;
    M2C_FIELD(var_r3_2, s16 *, 0x38) = 0;
    M2C_FIELD(var_r3_2, f32 *, 0x34) = (f32) lbl_8038A568;
    M2C_FIELD(var_r3_2, s32 *, 0x3C) = 0;
    var_r3_2 += 0x40;
loop_35:
    if (var_r6_2 < (s32) lbl_80386428) {
        goto block_34;
    }
    goto block_38;
block_37:
    lbl_80386428 = 0;
block_38:
    var_r3 = (M2C_UNK *) lbl_80386424;
    if (var_r3 == NULL) {
        goto block_42;
    }
    if ((s8) lbl_80386148 == 0) {
        goto block_41;
    }
    return fn_800C53EC((s32) var_r3, (s32) fn_80114788);
block_41:
    var_r3 = (int *) (fn_8001A884((s32) var_r3, (s32) &lbl_802DD350, var_r31_2, (s32) fn_80114788));
block_42:
    return (u32) var_r3;
}
