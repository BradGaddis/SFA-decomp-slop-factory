#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800134B4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80029860(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80094B80(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80094D18(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK fn_80011CCC(void *, void *);          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
extern "C" const f32 lbl_803882D4;

extern "C" u32 fn_800815A4(u32 arg0) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))

    s16 temp_r29_2;
    s32 temp_r29_3;
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r4;
    s32 var_r30;
    s8 var_r4;
    u32 temp_r29;
    u32 var_r3;
    u8 temp_r6;
    u8 *temp_r31_3;
    u8 *temp_r5;
    u8 *temp_r6_2;

    var_r3 = arg0;
    temp_r29 = var_r3;
    temp_r6 = M2C_FIELD(var_r3, u8 *, 0x200);
    temp_r31_3 = (unsigned char *) (temp_r29 + ((s8) temp_r6 * 2));
    if (M2C_FIELD(temp_r31_3, s16 *, 0x21A) == 0) {
        goto block_37;
    }
    temp_r0 = (s8) temp_r6 * 0x24;
    temp_r5 = (u8 *)&lbl_8022BB20 + temp_r0;
    temp_r4 = M2C_FIELD(temp_r5, s32 *, 0x20);
    if (!(temp_r4 & 2)) {
        goto block_3;
    }
    var_r4 = (s8) M2C_FIELD(temp_r29, u8 *, 0x10C);
    goto block_11;
block_3:
    if (!(temp_r4 & 1)) {
        goto block_8;
    }
    if ((s8) M2C_FIELD(temp_r29, u8 *, 0x10F) == 0) {
        goto block_7;
    }
    if ((u16) M2C_FIELD(temp_r29, u16 *, 0x24E) < 0x1900U) {
        goto block_7;
    }
    var_r4 = 1;
    M2C_FIELD(temp_r29, s8 *, 0x10E) = 0;
    goto block_11;
block_7:
    var_r4 = (s8) M2C_FIELD(temp_r29, u8 *, 0x10D) | (s8) M2C_FIELD(temp_r29, u8 *, 0x135);
    goto block_11;
block_8:
    if (!(temp_r4 & 8)) {
        goto block_10;
    }
    var_r4 = (s8) M2C_FIELD(temp_r29, u8 *, 0x10D) | (s8) M2C_FIELD(temp_r29, u8 *, 0x135);
    goto block_11;
block_10:
    var_r4 = (s8) M2C_FIELD(temp_r29, u8 *, 0x10D);
block_11:
    var_r3 = (u32) M2C_FIELD(temp_r29, u8 *, 0x1FE);
    if ((s32) var_r3 != 3) {
        goto block_13;
    }
    var_r3 = M2C_FIELD(temp_r5, s32 *, 0x20) & 4;
    if (var_r3 == 0) {
        goto block_14;
    }
block_13:
    var_r30 = (s8) temp_r6 + 0x47;
    goto block_15;
block_14:
    var_r30 = (s8) temp_r6 + 0x59;
block_15:
    if (var_r4 == 0) {
        goto block_37;
    }
    var_r3 = M2C_FIELD(temp_r5, s32 *, 0x20) & 8;
    if (var_r3 == 0) {
        goto block_20;
    }
    M2C_FIELD(temp_r29, s8 *, 0x1FF) = 3;
    if ((u32) M2C_FIELD(temp_r29, u32 *, 0x104) == 0U) {
        goto block_37;
    }
    fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_80011CCC((void *)(&arg_sp40),(void *)(&arg_sp10));
    fn_80029860(M2C_FIELD(temp_r29, u32 *, 0x104) + 0x154, (u32) &arg_sp40, (u32) (s8) M2C_FIELD(temp_r29, u8 *, 0x1FA));
    M2C_FIELD(temp_r29, s8 *, 0x215) = 1;
    var_r3 = (u32) M2C_FIELD(temp_r31_3, s16 *, 0x21A);
    if ((s32) var_r3 <= 0) {
        goto block_37;
    }
    M2C_FIELD(temp_r31_3, s16 *, 0x21A) = (s16) (var_r3 - 1);
    M2C_FIELD(temp_r29, s8 *, 0x219) = 1;
    return var_r3;
block_20:
    ((s32)0);
    if (M2C_FIELD(temp_r29, f32 *, 0x25C) != lbl_803882D4) {
        goto block_36;
    }
    M2C_FIELD(temp_r29, s8 *, 0x1FF) = 4;
    if (!(M2C_FIELD(temp_r5, s32 *, 0x20) & 4)) {
        goto block_24;
    }
    if (M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(temp_r29, u8 *, 0x1FE) * 0xC)), s16 *, 0xA) & 0x10) {
        goto block_24;
    }
    M2C_FIELD(temp_r29, u8 *, 0x1FE) = 5U;
block_24:
    if (M2C_FIELD(temp_r29, s16 *, 0x336) == var_r30) {
        goto block_32;
    }
    temp_r31 = M2C_FIELD(temp_r29, s32 *, 0x32C);
    var_r3 = temp_r29 + 0x330;
    temp_r6_2 = (u8 *)&lbl_8022BB20 + temp_r0;
    temp_r29_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(temp_r29, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r29_2 == 0) {
        goto block_37;
    }
    if ((s16) M2C_FIELD(var_r3, s16 *, 6) == var_r30) {
        goto block_37;
    }
    if (lbl_803882D4 != M2C_FIELD(temp_r6_2, f32 *, 0x10)) {
        goto block_30;
    }
    var_r3 = fn_80094D18((s32) var_r3, var_r30, (s32) &lbl_8022C1E0, (s32) temp_r6_2, ((s32)0), ((s32)0));
    if (temp_r29_2 != 1) {
        goto block_37;
    }
    return fn_80094D18(temp_r31, var_r30, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_30:
    var_r3 = fn_80094B80((s32) var_r3, var_r30, (s32) &lbl_8022C1E0, (s32) temp_r6_2, ((s32)0), ((s32)0), ((s32)0));
    if (temp_r29_2 != 1) {
        goto block_37;
    }
    return fn_80094B80(temp_r31, var_r30, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_32:
    M2C_FIELD(temp_r29, s16 *, 0x336) = 2;
    var_r3 = temp_r29 + 0x330;
    temp_r31_2 = M2C_FIELD(temp_r29, s32 *, 0x32C);
    temp_r29_3 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(temp_r29, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r29_3 == 0) {
        goto block_37;
    }
    if ((s16) M2C_FIELD(var_r3, s16 *, 6) == var_r30) {
        goto block_37;
    }
    /* add `extern f32 fn_80094D18(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80094D18((s32) var_r3, var_r30, (s32) (temp_r5 + 0x20), (s32) (s8) temp_r6, ((s32)0), ((s32)0));
    if (temp_r29_3 != 1) {
        goto block_37;
    }
    return fn_80094D18(temp_r31_2, var_r30, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_36:
    M2C_FIELD(temp_r29, s8 *, 0x135) = 1;
block_37:
    return var_r3;
}
