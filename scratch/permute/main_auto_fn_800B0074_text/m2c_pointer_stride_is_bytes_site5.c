#include "types.h"

extern M2C_UNK memcpy();                  /* extern */
extern void *lbl_80386070;
extern const f32 lbl_80388F78;

void fn_800B0074(u32 arg0) {
    u32 var_r28;
    void *sp2C;
    f32 sp24;
    void *sp8;
    s32 temp_r27_2;
    s32 temp_r28;
    s32 var_r23_3;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r25;
    s32 var_r25_3;
    u32 var_r23_4;
    s32 var_r31;
    u32 temp_r27;
    u32 temp_r28_2;
    u32 var_r22;
    s32 var_r26;
    u32 var_r25_2;
    u32 var_r27;
    f32 sp48;
    u32 var_r30_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 *temp_r22;
    u8 *temp_r24;
    u8 *var_r23;
    u8 *var_r23_2;
    u8 *var_r26_2;
    u8 *var_r30;
    u8 *var_r31_2;

    if ((void *) lbl_80386070 == NULL) {
        goto block_37;
    }
    M2C_FIELD(arg0, s32 *, 8) = (s32) ((s32)0);
    M2C_FIELD(arg0, u32 *, 0xC) = (u32) ((s32)0);
    if ((s32) M2C_FIELD(lbl_80386070, s32 *, 0x1C8) == 0) {
        goto block_23;
    }
    var_r30 = M2C_FIELD(lbl_80386070, void **, 0x1CC);
    var_r31 = 0;
    goto loop_13;
block_3:
    if ((u8) M2C_FIELD(var_r30, u8 *, 1) != 0) {
        goto block_12;
    }
    if ((u8) M2C_FIELD(var_r30, u8 *, 0) != 1) {
        goto block_12;
    }
    temp_r27 = M2C_FIELD(arg0, u32 *, 0xC);
    var_r24 = M2C_FIELD(arg0, s32 *, 8);
    var_r23 = M2C_FIELD(var_r30, void **, 0xC);
    fn_80177F4C(&sp2C, M2C_FIELD(var_r30, void **, 4));
    sp48 = lbl_80388F78;
    temp_r28 = (s32) M2C_FIELD(sp2C, u16 *, 2) >> 1;
    fn_80179A94(temp_r27, (u32) &sp2C, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8017A544(var_r24, (s32) temp_r27, (s32) &sp2C, ((s32)0), ((s32)0), ((s32)0));
    *((s32 *) &var_r26) = var_r24;
    var_r25 = var_r24;
    var_r27 = 0U;
    goto loop_7;
block_6:
    memcpy(var_r25, var_r26 + 0x40, 0x40);
    var_r26 += 0x80;
    var_r25 += 0x40;
    var_r27 += 1;
loop_7:
    if (var_r27 < (u32) temp_r28) {
        goto block_6;
    }
    fn_8015CD34();
    var_r25_2 = 0U;
    goto loop_10;
block_9:
    fn_8015D214(var_r24);
    fn_8015DE64(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(var_r23);
    var_r24 += 0x40;
    var_r23 += 0x40;
    var_r25_2 += 1;
loop_10:
    if (var_r25_2 < (u32) temp_r28) {
        goto block_9;
    }
    fn_8015CD98();
block_12:
    var_r31 += 1;
    var_r30 += 8;
loop_13:
    if (var_r31 < (s32) M2C_FIELD(lbl_80386070, s32 *, 0x1C8)) {
        goto block_3;
    }
    var_r23_2 = M2C_FIELD(arg0, void **, 0x20);
    var_r22 = 0U;
    goto loop_21;
block_15:
    temp_r0 = M2C_FIELD(var_r23_2, u8 *, 0);
    if ((s32) temp_r0 >= 0xF) {
        goto block_18;
    }
    if ((s32) temp_r0 == 8) {
        goto block_19;
    }
    goto block_20;
block_18:
    if ((s32) temp_r0 >= 0x11) {
        goto block_20;
    }
block_19:
    temp_r24 = M2C_FIELD(var_r23_2, void **, 4);
    fn_80177F4C(temp_r24 + 0x14, *(M2C_FIELD(lbl_80386070, u8 **, 0x1CC) + ((M2C_FIELD(temp_r24, s32 *, 8) * 8) - 4)));
    M2C_FIELD(temp_r24, s32 *, 0x10) = (s32) *(M2C_FIELD(lbl_80386070, u8 **, 0x1CC) + ((M2C_FIELD(temp_r24, s32 *, 0x10) * 8) - 4));
block_20:
    var_r22 += 1;
    var_r23_2 += 0x30;
loop_21:
    if (var_r22 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        goto block_15;
    }
    return;
block_23:
    var_r31_2 = M2C_FIELD(arg0, void **, 0x20);
    var_r30_2 = 0U;
    goto loop_36;
block_24:
    temp_r0_2 = M2C_FIELD(var_r31_2, u8 *, 0);
    if ((s32) temp_r0_2 >= 0xF) {
        goto block_27;
    }
    if ((s32) temp_r0_2 == 8) {
        goto block_28;
    }
    goto block_35;
block_27:
    if ((s32) temp_r0_2 >= 0x11) {
        goto block_35;
    }
block_28:
    temp_r22 = M2C_FIELD(var_r31_2, void **, 4);
    temp_r28_2 = M2C_FIELD(arg0, u32 *, 0xC);
    var_r25_3 = M2C_FIELD(arg0, s32 *, 8);
    var_r26_2 = M2C_FIELD(temp_r22, void **, 0x10);
    fn_80177F4C(&sp8, M2C_FIELD(temp_r22, void **, 4));
    sp24 = lbl_80388F78;
    temp_r27_2 = (s32) M2C_FIELD(sp8, u16 *, 2) >> 1;
    fn_80179A94(temp_r28_2, (u32) &sp8, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8017A544(var_r25_3, (s32) temp_r28_2, (s32) &sp8, ((s32)0), ((s32)0), ((s32)0));
    var_r23_3 = var_r25_3;
    var_r24_2 = var_r25_3;
    var_r28 = 0U;
    goto loop_30;
block_29:
    memcpy(var_r24_2, var_r23_3 + 0x40, 0x40);
    var_r23_3 = (u8 *) var_r23_3 + 0x80;
    var_r24_2 += 0x40;
    var_r28 += 1;
loop_30:
    if (var_r28 < (u32) temp_r27_2) {
        goto block_29;
    }
    fn_8015CD34();
    var_r23_4 = 0U;
    goto loop_33;
block_32:
    fn_8015D214(var_r25_3);
    fn_8015DE64(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(var_r26_2);
    var_r25_3 += 0x40;
    var_r26_2 += 0x40;
    var_r23_4 += 1;
loop_33:
    if (var_r23_4 < (u32) temp_r27_2) {
        goto block_32;
    }
    fn_8015CD98();
    fn_80177F4C(temp_r22 + 0x14, M2C_FIELD(temp_r22, void **, 8));
block_35:
    var_r30_2 += 1;
    var_r31_2 += 0x30;
loop_36:
    if (var_r30_2 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        goto block_24;
    }
block_37:
    return;
}
