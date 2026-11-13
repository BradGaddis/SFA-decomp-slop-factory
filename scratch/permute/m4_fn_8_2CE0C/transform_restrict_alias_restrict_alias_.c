#include "types.h"

extern s32 fn_8_2BB0();           /* extern */
extern M2C_UNK fn_8_39BB0();             /* extern */
extern s32 fn_8_39DA8();                          /* extern */
extern M2C_UNK fn_8_420C0();       /* extern */

void fn_8_2CE0C(void * __restrict arg0, void * __restrict *arg1, void * __restrict arg2) {
    void *self = arg0;
    M2C_UNK sp18;
    s32 sp10;
    u8 spC;
    s32 sp8;
    void *temp_r31;
    void *temp_r6;

    u8 *sp14;
    M2C_FIELD(*arg1, M2C_UNK (**)(M2C_UNK *), 0x58)(&sp18);
    M2C_FIELD(self, void **, 0) = arg2;
    M2C_FIELD(self, void **, 8) = NULL;
    M2C_FIELD(self, s32 *, 0xC) = 0;
    temp_r6 = M2C_FIELD(self, void **, 0);
    M2C_FIELD(self, s32 *, 4) = fn_8_2BB0(M2C_FIELD(temp_r6, s32 *, 4), 7, fn_8_39DA8(&sp18), temp_r6);
    if ((s32) M2C_FIELD(self, s32 *, 4) != -1) {
        goto block_2;
    }
    temp_r31 = M2C_FIELD(self, u8 **, 0) + 8;
    fn_8_420C0(&sp10, temp_r31, &sp18);
    sp8 = sp10;
    M2C_FIELD(self, void **, 8) = temp_r31;
    spC = (unsigned char) (sp14);
    M2C_FIELD(self, s32 *, 0xC) = (s32) (sp10 + 0xC);
block_2:
    fn_8_39BB0(&sp18, -1);
    return;
}
