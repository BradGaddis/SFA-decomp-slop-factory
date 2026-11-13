#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80200B40;
__declspec(section ".data") extern M2C_UNK lbl_8021D06C;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
extern const M2C_UNK lbl_80386C78;
extern const M2C_UNK lbl_80386C80;
extern const M2C_UNK lbl_80386C88;
extern const M2C_UNK lbl_80386C90;
extern const M2C_UNK lbl_80386C98;
extern M2C_UNK lbl_80386C9C;

void fn_80011798(void) {
    M2C_UNK *var_r30;
    M2C_UNK *var_r6;
    s32 var_ctr;
    s32 var_r29;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3;
    u8 temp_r3_2;
    void *temp_r28;
    u8 *temp_r6;

    fn_8001CCE0(NULL);
    var_r29 = 0;
    var_r30 = &lbl_8029E460;
loop_1:
    temp_r28 = var_r30 + 0xDC;
    if (strncmp(temp_r28, (u8 *)&lbl_80200B40 + 0x84, 0x10) != 0) {
        goto block_3;
    }
    fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C78, ((s32)0), ((s32)0));
    goto block_11;
block_3:
    if (strncmp(temp_r28, (u8 *)&lbl_80200B40 + 0x94, 0x10) != 0) {
        goto block_5;
    }
    fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C80, ((s32)0), ((s32)0));
    goto block_11;
block_5:
    if (strncmp(temp_r28, (u8 *)&lbl_80200B40 + 0xA4, 0x10) != 0) {
        goto block_7;
    }
    fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C88, ((s32)0), ((s32)0));
    goto block_11;
block_7:
    if (strncmp(temp_r28, &lbl_80386C90, 0x10) != 0) {
        goto block_9;
    }
    fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C98, ((s32)0), ((s32)0));
    goto block_11;
block_9:
    if (strncmp(temp_r28, (u8 *)&lbl_80200B40 + 0xB0, 0x10) != 0) {
        goto block_11;
    }
    fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C9C, ((s32)0), ((s32)0));
block_11:
    var_r29 += 1;
    var_r30 += 0x1B4;
    if (var_r29 < 0x14) {
        goto loop_1;
    }
    var_r6 = &lbl_8021D06C;
    var_ctr = 8;
loop_13:
    if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) == 0) {
        goto block_18;
    }
    temp_r3 = M2C_FIELD(var_r6, u8 *, 0);
    if (!(temp_r3 & 4)) {
        goto block_16;
    }
    M2C_FIELD(var_r6, u8 *, 0) = (u8) (temp_r3 | 8);
block_16:
    temp_r0 = M2C_FIELD(var_r6, u8 *, 0);
    M2C_FIELD(var_r6, u8 *, 1) = temp_r0;
    M2C_FIELD(var_r6, u8 *, 2) = temp_r0;
    if (!(M2C_FIELD(var_r6, u8 *, 2) & 8)) {
        goto block_18;
    }
    M2C_FIELD(var_r6, u8 *, 4) = (u8) (M2C_FIELD(var_r6, u8 *, 4) & 0xFFFFFFFB);
block_18:
    temp_r6 = (unsigned char *) (var_r6 + 7);
    if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) == 0) {
        goto block_23;
    }
    temp_r3_2 = M2C_FIELD(var_r6, u8 *, 7);
    if (!(temp_r3_2 & 4)) {
        goto block_21;
    }
    M2C_FIELD(var_r6, u8 *, 7) = (u8) (temp_r3_2 | 8);
block_21:
    temp_r0_2 = M2C_FIELD(var_r6, u8 *, 7);
    M2C_FIELD(temp_r6, u8 *, 1) = temp_r0_2;
    M2C_FIELD(temp_r6, u8 *, 2) = temp_r0_2;
    if (!(M2C_FIELD(temp_r6, u8 *, 2) & 8)) {
        goto block_23;
    }
    M2C_FIELD(temp_r6, u8 *, 4) = (u8) (M2C_FIELD(temp_r6, u8 *, 4) & 0xFFFFFFFB);
block_23:
    var_r6 = (int *) (temp_r6 + 7);
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_13;
    }
    return;
}
