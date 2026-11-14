#include "types.h"





#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001747C();
extern "C" M2C_UNK fn_8001A598(M2C_UNK, void *);
extern "C" M2C_UNK fn_8001A658(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029BD9C;
extern "C" s32 lbl_80385C18;
extern "C" s32 lbl_80385C28;

extern "C" u32 fn_8001915C(u32 arg0) {
    M2C_UNK sp8;
    M2C_UNK *var_r10;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_ctr_2;
    s32 var_r31;
    s32 var_r3;
    s32 var_r8;
    u32 temp_r0;
    u32 var_ctr;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;

    u8 *sp40;
    if ((s32) lbl_80385C18 > 0) {
        goto block_2;
    }
    return -1U;
block_2:
    var_r31 = 0;
    fn_8001A598((s32) arg0,(void *)((void *)((void *)(&sp8))));
    fn_8001747C();
    if ((u32) sp40 == 3) {
        goto block_4;
    }
    var_r31 = -1;
    lbl_80385C28 = 0x20;
block_4:
    if (var_r31 == 0) {
        goto block_13;
    }
    fn_8001747C();
    fn_8001A658(M2C_FIELD(&lbl_8029BD9C, s32 *, 0x18));
    if ((s32) lbl_80385C18 <= 0) {
        goto block_13;
    }
    temp_r4 = lbl_80385C18 - 1;
    var_r8 = 0;
    var_r10 = &lbl_8029BD9C;
    var_r3 = temp_r4;
    if (temp_r4 <= 0) {
        goto block_12;
    }
    temp_r0 = (u32) temp_r4 >> 1U;
    var_ctr = temp_r0;
    if (!temp_r0) {
        goto block_10;
    }
loop_8:
    temp_r5 = (var_r8 + 1) * 0x1C;
    temp_r6 = var_r8 + 2;
    var_r8 += 2;
    temp_r9 = (u8 *)&lbl_8029BD9C + temp_r5;
    M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9, s32 *, 0);
    M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9, s32 *, 4);
    M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9, s32 *, 8);
    M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9, s32 *, 0xC);
    M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9, s32 *, 0x10);
    M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9, s32 *, 0x14);
    temp_r9_2 = (u8 *)&lbl_8029BD9C + (temp_r6 * 0x1C);
    M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9, s32 *, 0x18);
    M2C_FIELD(var_r10, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0);
    M2C_FIELD(var_r10, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9_2, s32 *, 4);
    M2C_FIELD(var_r10, s32 *, 0x24) = (s32) M2C_FIELD(temp_r9_2, s32 *, 8);
    M2C_FIELD(var_r10, s32 *, 0x28) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0xC);
    M2C_FIELD(var_r10, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x10);
    M2C_FIELD(var_r10, s32 *, 0x30) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x14);
    M2C_FIELD(var_r10, s32 *, 0x34) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x18);
    var_r10 += 0x38;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_8;
    }
    var_r3 &= 1;
    if (var_r3 == 0) {
        goto block_12;
    }
block_10:
    var_ctr_2 = var_r3;
loop_11:
    temp_r6_2 = var_r8 + 1;
    var_r8 += 1;
    temp_r9_3 = (u8 *)&lbl_8029BD9C + (temp_r6_2 * 0x1C);
    M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0);
    M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9_3, s32 *, 4);
    M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9_3, s32 *, 8);
    M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0xC);
    M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x10);
    M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x14);
    M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x18);
    var_r10 += 0x1C;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_11;
    }
block_12:
    lbl_80385C18 = temp_r4;
block_13:
    return (u32) var_r31;
}
