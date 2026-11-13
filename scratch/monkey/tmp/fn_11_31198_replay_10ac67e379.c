#include "types.h"

extern M2C_UNK fn_11_34498();                              /* extern */
extern M2C_UNK fn_11_34784(); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1488;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802B2900;
extern u8 *lbl_80386450;

s32 fn_11_31198(void) {
    s32 temp_r24;
    s32 temp_r25;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r4;
    s32 var_r8;
    u32 temp_r31;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    u8 *var_r5;
    u8 *var_r6;

    if ((void *) lbl_80386450 != NULL) {
        goto block_2;
    }
    return -1;
block_2:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
        goto block_4;
    }
    return -1;
block_4:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 0) {
        goto block_6;
    }
    return -1;
block_6:
    temp_r31 = M2C_FIELD(lbl_80386450, u32 *, 0x10C);
    fn_8003CE84((u32) &lbl_802B2900, temp_r31);
    var_r8 = 0;
    var_r5 = lbl_80386450;
loop_7:
    if ((u32) (M2C_FIELD(var_r5, s32 *, 0) + 0x10000) == 0xFFFF) {
        goto block_11;
    }
    var_r6 = M2C_FIELD(var_r5, void **, 8);
    var_ctr = 0x40;
loop_9:
    M2C_FIELD(var_r6, s32 *, 0) = 0;
    M2C_FIELD(var_r6, s32 *, 4) = 0;
    M2C_FIELD(var_r6, s32 *, 8) = 0;
    M2C_FIELD(var_r6, s8 *, 0xB) = -1;
    M2C_FIELD(var_r6, s32 *, 0xC) = 0;
    M2C_FIELD(var_r6, s32 *, 0x10) = 0;
    M2C_FIELD(var_r6, s32 *, 0x14) = 0;
    M2C_FIELD(var_r6, s8 *, 0x17) = -1;
    M2C_FIELD(var_r6, s32 *, 0x18) = 0;
    M2C_FIELD(var_r6, s32 *, 0x1C) = 0;
    M2C_FIELD(var_r6, s32 *, 0x20) = 0;
    M2C_FIELD(var_r6, s8 *, 0x23) = -1;
    M2C_FIELD(var_r6, s32 *, 0x24) = 0;
    M2C_FIELD(var_r6, s32 *, 0x28) = 0;
    M2C_FIELD(var_r6, s32 *, 0x2C) = 0;
    M2C_FIELD(var_r6, s8 *, 0x2F) = -1;
    var_r6 += 0x30;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_9;
    }
    var_r8 += 1;
    var_r5 += 0x18;
    if (var_r8 < 8) {
        goto loop_7;
    }
block_11:
    fn_11_34498();
    if (lbl_80386450 == NULL) {
        goto block_13;
    }
    M2C_FIELD(lbl_80386450, s32 *, 0x14) = 0;
block_13:
    temp_r3 = lbl_80386450 + 0x18;
    if (temp_r3 == NULL) {
        goto block_15;
    }
    M2C_FIELD(temp_r3, s32 *, 0x14) = 0;
block_15:
    temp_r3_2 = lbl_80386450 + 0x30;
    if (temp_r3_2 == NULL) {
        goto block_17;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 0;
block_17:
    temp_r3_3 = lbl_80386450 + 0x48;
    if (temp_r3_3 == NULL) {
        goto block_19;
    }
    M2C_FIELD(temp_r3_3, s32 *, 0x14) = 0;
block_19:
    temp_r3_4 = lbl_80386450 + 0x60;
    if (temp_r3_4 == NULL) {
        goto block_21;
    }
    M2C_FIELD(temp_r3_4, s32 *, 0x14) = 0;
block_21:
    temp_r3_5 = lbl_80386450 + 0x78;
    if (temp_r3_5 == NULL) {
        goto block_23;
    }
    M2C_FIELD(temp_r3_5, s32 *, 0x14) = 0;
block_23:
    temp_r3_6 = lbl_80386450 + 0x90;
    if (temp_r3_6 == NULL) {
        goto block_25;
    }
    M2C_FIELD(temp_r3_6, s32 *, 0x14) = 0;
block_25:
    temp_r3_7 = lbl_80386450 + 0xA8;
    if (temp_r3_7 == NULL) {
        goto block_27;
    }
    M2C_FIELD(temp_r3_7, s32 *, 0x14) = 0;
block_27:
    if ((void *) lbl_80386450 == NULL) {
        goto block_31;
    }
    var_r4 = 0;
    var_ctr_2 = 0x24;
loop_29:
    temp_r25 = var_r4 + 0x250;
    temp_r24 = var_r4 + 0x370;
    *(lbl_80386450 + temp_r24) = 0;
    *(lbl_80386450 + temp_r25) = 0;
    *(lbl_80386450 + (temp_r24 + 1)) = 0;
    var_r4 += 8;
    *(lbl_80386450 + (temp_r25 + 1)) = 0;
    *(lbl_80386450 + (temp_r24 + 2)) = 0;
    *(lbl_80386450 + (temp_r25 + 2)) = 0;
    *(lbl_80386450 + (temp_r24 + 3)) = 0;
    *(lbl_80386450 + (temp_r25 + 3)) = 0;
    *(lbl_80386450 + (temp_r24 + 4)) = 0;
    *(lbl_80386450 + (temp_r25 + 4)) = 0;
    *(lbl_80386450 + (temp_r24 + 5)) = 0;
    *(lbl_80386450 + (temp_r25 + 5)) = 0;
    *(lbl_80386450 + (temp_r24 + 6)) = 0;
    *(lbl_80386450 + (temp_r25 + 6)) = 0;
    *(lbl_80386450 + (temp_r24 + 7)) = 0;
    *(lbl_80386450 + (temp_r25 + 7)) = 0;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_29;
    }
    M2C_FIELD(lbl_80386450, s32 *, 0x490) = 0;
block_31:
    M2C_FIELD(lbl_80386450, s16 *, 0x128) = 0;
    M2C_FIELD(lbl_80386450, s16 *, 0x12A) = 0;
    if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x184) == 0) {
        goto block_33;
    }
    fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x184));
block_33:
    M2C_FIELD(lbl_80386450, s16 *, 0xE8) = 0;
    M2C_FIELD(lbl_80386450, s16 *, 0xEA) = 0;
    M2C_FIELD(lbl_80386450, s16 *, 0xEC) = 0;
    M2C_FIELD(lbl_80386450, s16 *, 0xEE) = 0;
    if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) == 0) {
        goto block_35;
    }
    fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C));
block_35:
    M2C_FIELD(temp_r31, s32 *, 0x34) = 9;
    M2C_FIELD(lbl_80386450, u8 *, 0xC4) = (u8) ((M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF0) + 1);
    M2C_FIELD(lbl_80386450, u8 *, 0xC6) = (u8) M2C_FIELD(lbl_80386450, u8 *, 0xC4);
    M2C_FIELD(lbl_80386450, u8 *, 0xC5) = (u8) M2C_FIELD(lbl_80386450, u8 *, 0xC4);
    M2C_FIELD(lbl_80386450, s32 *, 0x6DC) = 0;
    M2C_FIELD(lbl_80386450, s32 *, 0x6E0) = 0;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xCC) = 0;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xCE) = 0;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) = 0;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xD2) = 0;
    M2C_FIELD(&lbl_802A2D20, f32 *, 0xD4) = (f32) lbl_11_rodata_1488;
    M2C_FIELD(&lbl_802A2D20, f32 *, 0xD8) = (f32) lbl_11_rodata_1488;
    fn_11_34784(M2C_FIELD(lbl_80386450, u8 *, 0xC4), &lbl_802A2D20, lbl_80386450, &lbl_80386450);
    return 0;
}