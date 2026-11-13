#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_8_242C8();             /* extern */
extern M2C_UNK fn_8_39790();     /* extern */
extern M2C_UNK fn_8_6578();               /* extern */
extern M2C_UNK fn_8_7634(); /* extern */

void fn_8_23E6C(u8 * __restrict arg0) {
    u8 *self = arg0;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    s32 sp78;
    s32 *sp74;
    void **sp70;
    s32 *sp6C;
    void **sp68;
    void **sp60;
    void **sp58;
    s32 *sp54;
    void **sp50;
    void **sp48;
    s32 *sp44;
    void **sp40;
    void **sp38;
    s32 *sp34;
    void **sp30;
    void **sp28;
    s32 *sp24;
    void **sp20;
    s32 *sp1C;
    void **sp18;
    void *sp14;
    M2C_UNK sp10;
    void *spC;
    M2C_UNK sp8;
    s32 *temp_r4;
    s32 *temp_r4_2;
    void **temp_r3_3;
    void **temp_r3_4;
    void **temp_r3_5;
    void **temp_r3_6;
    void **temp_r3_7;
    void **temp_r4_3;
    void **temp_r4_4;
    void **temp_r4_5;
    void **temp_r4_6;
    void *temp_r3;
    void *temp_r3_2;
    void *var_r30;

    u8 *sp84;
    u8 *sp80;
    u8 *sp7C;
    temp_r3 = M2C_FIELD(self, void **, 0x138);
    sp70 = M2C_FIELD(temp_r3, void ***, 8);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    sp74 = temp_r4;
    if (temp_r4 == NULL) {
        goto block_2;
    }
    *temp_r4 += 1;
block_2:
    sp14 = M2C_FIELD(self, void **, 0x138);
    fn_8_39790(&sp10, self + 0x134, &sp14);
    temp_r3_2 = M2C_FIELD(self, void **, 0x138);
    sp68 = M2C_FIELD(temp_r3_2, void ***, 8);
    temp_r4_2 = M2C_FIELD(temp_r3_2, s32 **, 0xC);
    sp6C = temp_r4_2;
    if (temp_r4_2 == NULL) {
        goto block_4;
    }
    temp_r4_2[0] += 1;
block_4:
    spC = M2C_FIELD(self, void **, 0x138);
    fn_8_39790(&sp8, self + 0x134, &spC);
    M2C_FIELD(*sp68, M2C_UNK (**)(s32 *, void **, void *), 0x54)(&sp78, sp68, self);
    sp88 = sp78;
    sp8C = (int) (sp7C);
    sp90 = (int) (sp80);
    sp94 = (int) (sp84);
    fn_8_7634(&sp60, 0, sp80, sp7C, sp78);
    temp_r4_3 = M2C_FIELD(self, void ***, 0xFC);
    M2C_FIELD(*temp_r4_3, M2C_UNK (**)(void ***, void **, s32 *), 0x38)(&sp58, temp_r4_3, &sp88);
    fn_8_242C8(&sp60, &sp58);
    fn_8_6578(&sp58, -1);
    if (sp60 == NULL) {
        goto block_8;
    }
    sp54 = sp74;
    sp50 = sp70;
    if (sp74 == NULL) {
        goto block_7;
    }
    *sp74 += 1;
block_7:
    temp_r3_3 = M2C_FIELD(self, void ***, 0xFC);
    M2C_FIELD(*temp_r3_3, M2C_UNK (**)(void **, s32 *, void ***), 0x3C)(temp_r3_3, &sp88, &sp50);
    fn_8_6578(&sp50, -1);
    fn_8_6578(&sp60, -1);
    fn_8_6578(&sp68, -1);
    fn_8_6578(&sp70, -1);
    return;
block_8:
    temp_r4_4 = M2C_FIELD(self, void ***, 0x10C);
    M2C_FIELD(*temp_r4_4, M2C_UNK (**)(void ***, void **, s32 *), 0x38)(&sp48, temp_r4_4, &sp88);
    fn_8_242C8(&sp60, &sp48);
    fn_8_6578(&sp48, -1);
    if (sp60 == NULL) {
        goto block_12;
    }
    sp44 = sp74;
    sp40 = sp70;
    if (sp74 == NULL) {
        goto block_11;
    }
    *sp74 += 1;
block_11:
    temp_r3_4 = M2C_FIELD(self, void ***, 0x10C);
    M2C_FIELD(*temp_r3_4, M2C_UNK (**)(void **, s32 *, void ***), 0x3C)(temp_r3_4, &sp88, &sp40);
    fn_8_6578(&sp40, -1);
    fn_8_6578(&sp60, -1);
    fn_8_6578(&sp68, -1);
    fn_8_6578(&sp70, -1);
    return;
block_12:
    var_r30 = M2C_FIELD(self, void **, 0x14C);
    goto loop_18;
block_13:
    temp_r4_5 = M2C_FIELD(var_r30, void ***, 8);
    M2C_FIELD(*temp_r4_5, M2C_UNK (**)(void ***, void **, s32 *), 0x38)(&sp38, temp_r4_5, &sp88);
    fn_8_242C8(&sp60, &sp38);
    fn_8_6578(&sp38, -1);
    if (sp60 == NULL) {
        goto block_17;
    }
    sp34 = sp74;
    sp30 = sp70;
    if (sp74 == NULL) {
        goto block_16;
    }
    *sp74 += 1;
block_16:
    temp_r3_5 = M2C_FIELD(var_r30, void ***, 8);
    M2C_FIELD(*temp_r3_5, M2C_UNK (**)(void **, s32 *, void ***), 0x3C)(temp_r3_5, &sp88, &sp30);
    fn_8_6578(&sp30, -1);
    fn_8_6578(&sp60, -1);
    fn_8_6578(&sp68, -1);
    fn_8_6578(&sp70, -1);
    return;
block_17:
    var_r30 = M2C_FIELD(var_r30, void **, 4);
loop_18:
    if (var_r30 != (void *) (self + 0x148)) {
        goto block_13;
    }
    temp_r4_6 = M2C_FIELD(self, void ***, 0xF4);
    M2C_FIELD(*temp_r4_6, M2C_UNK (**)(void ***, void **, s32 *), 0x38)(&sp28, temp_r4_6, &sp88);
    fn_8_242C8(&sp60, &sp28);
    fn_8_6578(&sp28, -1);
    if (sp60 == NULL) {
        goto block_23;
    }
    sp24 = sp74;
    sp20 = sp70;
    if (sp74 == NULL) {
        goto block_22;
    }
    *sp74 += 1;
block_22:
    temp_r3_6 = M2C_FIELD(self, void ***, 0xF4);
    M2C_FIELD(*temp_r3_6, M2C_UNK (**)(void **, s32 *, void ***), 0x3C)(temp_r3_6, &sp88, &sp20);
    fn_8_6578(&sp20, -1);
    fn_8_6578(&sp60, -1);
    fn_8_6578(&sp68, -1);
    fn_8_6578(&sp70, -1);
    return;
block_23:
    sp1C = sp74;
    sp18 = sp70;
    if (sp74 == NULL) {
        goto block_25;
    }
    sp74[0] += 1;
block_25:
    temp_r3_7 = M2C_FIELD(M2C_FIELD(self, void **, 0x148), void ***, 8);
    M2C_FIELD(*temp_r3_7, M2C_UNK (**)(void **, s32 *, void ***), 0x3C)(temp_r3_7, &sp88, &sp18);
    fn_8_6578(&sp18, -1);
    fn_8_6578(&sp60, -1);
    fn_8_6578(&sp68, -1);
    fn_8_6578(&sp70, -1);
    return;
}
