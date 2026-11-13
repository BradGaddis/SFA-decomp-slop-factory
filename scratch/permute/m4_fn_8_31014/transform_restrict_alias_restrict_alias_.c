#include "types.h"

extern s32 fn_8_2BB0();                   /* extern */
extern M2C_UNK fn_8_39BB0();   /* extern */
void *fn_8_3AFC0(void *, void **);                  /* extern */
extern M2C_UNK fn_8_3B644();      /* extern */
extern M2C_UNK fn_8_420C0();       /* extern */
extern M2C_UNK fn_8_42660();                         /* extern */

void fn_8_31014(u8 * __restrict arg0, void * __restrict arg1) {
    u8 *self = arg0;
    s32 sp3C;
    void *sp38;
    s32 sp34;
    u8 *sp30;
    M2C_UNK sp24;
    u8 sp20;
    s32 sp1C;
    s32 sp14;
    u8 sp10;
    s32 spC;
    M2C_UNK sp8;
    s32 temp_r3;
    s32 temp_r6;
    u32 *var_r30;
    u32 temp_r31;
    void *temp_r31_2;

    u8 *sp18;
    M2C_FIELD(self, void **, 0x28) = arg1;
    fn_8_42660(self + 0x18);
    var_r30 = M2C_FIELD(M2C_FIELD(self, void **, 0), u32 *(**)(void *), 0xA8)(self);
    goto loop_4;
block_1:
    sp30 = arg1;
    sp38 = NULL;
    sp3C = 0;
    temp_r3 = fn_8_2BB0(M2C_FIELD(arg1, s32 *, 4), 7, temp_r31);
    sp34 = temp_r3;
    if (temp_r3 != -1) {
        goto block_3;
    }
    fn_8_3B644(&sp24, temp_r31, &sp8);
    temp_r31_2 = sp30 + 8;
    fn_8_420C0(&sp14, temp_r31_2, &sp24);
    temp_r6 = sp14 + 0xC;
    spC = sp14;
    sp10 = (unsigned char) (sp18);
    sp1C = sp14;
    sp20 = (unsigned char) (sp18);
    sp38 = temp_r31_2;
    sp3C = temp_r6;
    fn_8_39BB0(&sp24, -1, sp14, temp_r6);
block_3:
    M2C_FIELD(fn_8_3AFC0(self + 0x18, &sp30), u32 **, 0x10) = var_r30;
    var_r30 += 0x10;
loop_4:
    if (var_r30 == NULL) {
        goto block_6;
    }
    temp_r31 = *var_r30;
    if (temp_r31 != 0U) {
        goto block_1;
    }
block_6:
    return;
}
