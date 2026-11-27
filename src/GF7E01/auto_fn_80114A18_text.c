#include "types.h"



 M2C_UNK M2C_BITS_F32(M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
 M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
 M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
 M2C_UNK fn_80106FBC(void *);
 M2C_UNK fn_8015E8A8(void *, void *, void *);
 f32 fn_8015ECE4();

 u32 fn_800C2A5C();                                  /* extern */
 M2C_UNK fn_8011542C();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
 extern void *lbl_80386420;
 extern u16 *lbl_80386424;
 extern volatile s32 lbl_80386428;

 u32 fn_80114A18(u32 arg0, f32 farg0) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x10))

    u16 temp_r3;
    s32 var_r28_2;
    s32 var_r29;
    u16 *var_r28;
    u16 *var_r31;
    u16 *var_r4;
    u32 *temp_r4;
    s32 var_r5;

    var_r29 = 0;
    var_r28 = lbl_80386424;
    var_r31 = var_r28;
    goto loop_7;
block_1:
    if (!(M2C_FIELD(var_r28, u16 *, 0) & 0x8000)) {
        goto block_6;
    }
    temp_r4 = M2C_FIELD(var_r28, u32 **, 4);
    if (temp_r4 == NULL) {
        goto block_6;
    }
    if ((u32) *temp_r4 != (u32) M2C_FIELD(var_r28, u32 *, 8)) {
        goto block_5;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4);
    fn_8003CFD0((u32) &lbl_802B2900, (M2C_UNK)((u32) M2C_FIELD(var_r28, u32 **, 4)) );
block_5:
    M2C_FIELD(var_r28, u16 *, 0) |= 0x2000;
block_6:
    var_r29 += 1;
    var_r28 += 0x20;
loop_7:
    if (var_r29 < (s32) lbl_80386428) {
        goto block_1;
    }
    var_r4 = lbl_80386424;
    var_r5 = 0;
    goto loop_12;
block_9:
    temp_r3 = *var_r4;
    if (!(temp_r3 & 0x8000)) {
        goto block_11;
    }
    *var_r4 = temp_r3 & ~0x6000;
block_11:
    var_r5 += 1;
    var_r4 += 0x20;
loop_12:
    if (var_r5 < (s32) lbl_80386428) {
        goto block_9;
    }
    fn_8011542C();
    fn_80106FBC(&arg_sp20);
    var_r28_2 = 0;
    goto loop_19;
block_14:
    if ((s16) M2C_FIELD(var_r31, s16 *, 0x2C) >= (s32) arg0) {
        goto block_16;
    }
    M2C_FIELD(var_r31, u16 *, 0) |= 0x6000;
    goto block_18;
block_16:
    fn_8015E8A8(&arg_sp10, (void *)(M2C_UNK)(var_r31 + 0x8) , &arg_sp20);
    if (!(fn_8015ECE4() < farg0)) {
        goto block_18;
    }
    M2C_FIELD(var_r31, u16 *, 0) |= 0x6000;
block_18:
    var_r28_2 += 1;
    var_r31 += 0x40;
loop_19:
    if (var_r28_2 < (s32) lbl_80386428) {
        goto block_14;
    }
    if ((void *) lbl_80386420 == NULL) {
        goto block_22;
    }
    M2C_FIELD(lbl_80386420, s16 *, 0x3C) = (s16) ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0) & ((s32) (-(s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0) & ~(s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0)) >> 0x1F));
block_22:
    return fn_800C2A5C();
}