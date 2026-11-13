#include "types.h"

extern s32 fn_8_2B54();                            /* extern */
extern s32 fn_8_2BB0();             /* extern */
extern M2C_UNK fn_8_39BB0();   /* extern */
extern M2C_UNK fn_8_3B644(); /* extern */
extern M2C_UNK fn_8_420C0();       /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern M2C_UNK fn_8_7634();                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_4F8;

void fn_8_33F30(s32 arg0, void * __restrict arg1) {
    void *self = arg1;
    s32 sp34;
    void *sp30;
    s32 sp2C;
    u8 *sp28;
    M2C_UNK sp1C;
    s32 sp14;
    u8 sp10;
    s32 spC;
    M2C_UNK sp8;
    s32 temp_r3_4;
    s32 temp_r3_6;
    s32 temp_r6;
    void **temp_r3;
    void *temp_r29;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_5;
    void *temp_r4;

    u8 *sp18;
    temp_r3 = M2C_FIELD(self, void ***, 0x2C);
    temp_r3_2 = M2C_FIELD(*temp_r3, void *(**)(void **), 0x28)(temp_r3);
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x94) != -1) {
        goto block_6;
    }
    temp_r3_3 = fn_8_4AB4(0x28);
    if (temp_r3_3 == NULL) {
        goto block_5;
    }
    temp_r4 = M2C_FIELD(self, void **, 0x28);
    sp30 = NULL;
    sp28 = temp_r4;
    sp34 = 0;
    temp_r3_4 = fn_8_2BB0(M2C_FIELD(temp_r4, s32 *, 4), 7, &lbl_8_rodata_4F8);
    sp2C = temp_r3_4;
    if (temp_r3_4 != -1) {
        goto block_4;
    }
    fn_8_3B644(&sp1C, &lbl_8_rodata_4F8, &sp8);
    temp_r29 = sp28 + 8;
    fn_8_420C0(&sp14, temp_r29, &sp1C);
    temp_r6 = sp14 + 0xC;
    spC = sp14;
    sp10 = (unsigned char) (sp18);
    sp30 = temp_r29;
    sp34 = temp_r6;
    fn_8_39BB0(&sp1C, -1, sp14, temp_r6);
block_4:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3_3, s32 *, 4) = 0;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1D68;
    M2C_FIELD(temp_r3_3, s8 *, 8) = 0;
    M2C_FIELD(temp_r3_3, void **, 0xC) = sp28;
    M2C_FIELD(temp_r3_3, s32 *, 0x10) = sp2C;
    M2C_FIELD(temp_r3_3, void **, 0x14) = sp30;
    M2C_FIELD(temp_r3_3, s32 *, 0x18) = sp34;
    M2C_FIELD(temp_r3_3, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x20) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x24) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x20) = 0;
block_5:
    fn_8_7634(arg0, temp_r3_3);
    return;
block_6:
    temp_r3_5 = fn_8_4AB4(0x28);
    if (temp_r3_5 == NULL) {
        goto block_8;
    }
    temp_r3_6 = fn_8_2B54(M2C_FIELD(self, s32 *, 0x38), M2C_FIELD(temp_r3_2, s32 *, 0x94));
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3_5, s32 *, 4) = 0;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_1D68;
    M2C_FIELD(temp_r3_5, s8 *, 8) = 0;
    M2C_FIELD(temp_r3_5, void **, 0xC) = (void *) M2C_FIELD(self, void **, 0x28);
    M2C_FIELD(temp_r3_5, s32 *, 0x10) = temp_r3_6;
    M2C_FIELD(temp_r3_5, s32 *, 0x14) = 0;
    M2C_FIELD(temp_r3_5, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_5, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_5, s32 *, 0x20) = 0;
    M2C_FIELD(temp_r3_5, s32 *, 0x24) = 0;
    M2C_FIELD(temp_r3_5, s32 *, 0x20) = 0;
block_8:
    fn_8_7634(arg0, temp_r3_5);
    return;
}
