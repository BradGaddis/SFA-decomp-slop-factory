#include "types.h"


u32 fn_802005C4(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp24;
    s32 sp20;
    s32 var_r27;
    u32 temp_r6;
    u32 var_r26;
    u32 var_r30;
    void *temp_r28;

    var_r30 = arg2;
    var_r26 = arg1;
    temp_r6 = (*(s32 *)0xCC006828 & ~0xFFFFFBFA) | 0xC0;
    M2C_FIELD((void *)0xCC006800, u32 *, 0x28) = temp_r6;
    sp24 = ((arg0 << 8) & 0x01FFFC00) | 0xA0000000;
    var_r27 = fn_80200828((u32) &sp24, 4U, 1U, temp_r6, ((s32)0), ((s32)0)) == 0;
loop_1:
    temp_r28 = (s32 *)0xCC000000 + 0x6800;
    if (M2C_FIELD(temp_r28, s32 *, 0x34) & 1) {
        goto loop_1;
    }
    goto loop_7;
block_3:
    sp20 = M2C_FIELD(var_r26, M2C_UNK *, 0);
    var_r26 += 4;
    var_r27 |= fn_80200828((u32) &sp20, 4U, 1U, ((s32)0), ((s32)0), ((s32)0)) == 0;
loop_4:
    if (M2C_FIELD(temp_r28, s32 *, 0x34) & 1) {
        goto loop_4;
    }
    var_r30 -= 4;
    if (0 <= var_r30) {
        goto loop_7;
    }
    var_r30 = 0;
loop_7:
    if ((s32) var_r30 != 0) {
        goto block_3;
    }
    M2C_FIELD((void *)0xCC006800, u32 *, 0x28) = (u32) (M2C_FIELD((void *)0xCC006800, u32 *, 0x28) & 0x405);
    return var_r27 == 0;
}
