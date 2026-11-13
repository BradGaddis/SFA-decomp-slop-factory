#include "types.h"

extern M2C_UNK fn_8_3B7DC();        /* extern */
void *fn_8_47CCC(s32, u32 *);                       /* extern */
extern M2C_UNK fn_8_47F5C();                 /* extern */
extern M2C_UNK fn_8_4A1C4();          /* extern */
extern s32 fn_8_4DA48();  /* extern */
extern M2C_UNK fn_8_4E02C();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_A40;

void fn_8_47DA8(s32 arg0, void const * __restrict arg1, u32 arg2) {
    void *self = arg1;
    u16 s0;
    s32 sp14;
    void *sp10;
    u32 spC;
    s32 sp8;
    M2C_UNK var_r5;
    M2C_UNK var_r6;
    s32 temp_r7;
    u32 temp_r0;
    u32 temp_r5;
    u32 temp_r6;
    u32 var_r3;
    u8 *temp_r3;
    void *var_r3_2;
    u8 *var_r7;
    void *var_r3_3;

    temp_r0 = M2C_FIELD(self, u32 *, 0x14);
    *((s32 *) &spC) = temp_r0;
    if (temp_r0 != 0U) {
        temp_r3 = (unsigned char *) (fn_801EF850(M2C_FIELD(fn_8_47CCC(arg0 + 0x150, &spC), u32 *, 0x10), 0U, (u32) ((u8 *)&lbl_8_data_A40 + 0x964), (u32) ((u8 *)&lbl_8_data_A40 + 0x5B0), 0U));
        if (arg2 < (u32) M2C_FIELD(temp_r3, u32 *, 0x24)) {
            var_r3 = (unsigned int) (*(M2C_FIELD(temp_r3, u8 ***, 0x28) + (arg2 * 4)));
        } else {
            var_r3 = 0U;
        }
        if (var_r3 != 0U) {
            fn_8_4E02C();
        }
        fn_8_47F5C(temp_r3, self);
        if (arg2 >= (u32) M2C_FIELD(temp_r3, u32 *, 0x24)) {
            temp_r5 = arg2 + 1;
            sp8 = 0;
            temp_r6 = M2C_FIELD(temp_r3, u32 *, 0x24);
            if (temp_r5 > temp_r6) {
                fn_8_3B7DC(temp_r3 + 0x20, M2C_FIELD(temp_r3, s32 *, 0x28) + (temp_r6 * 4), temp_r5 - temp_r6, &sp8);
            } else if (temp_r5 < temp_r6) {
                temp_r7 = M2C_FIELD(temp_r3, s32 *, 0x28);
                fn_8_4A1C4(temp_r3 + 0x20, temp_r7 + (temp_r5 * 4), temp_r7 + (temp_r6 * 4), temp_r7);
            }
        }
        var_r5 = 1;
        *(M2C_FIELD(temp_r3, u8 ***, 0x28) + (arg2 * 4)) = self;
        var_r6 = 1;
        var_r7 = NULL;
        var_r3_2 = M2C_FIELD(temp_r3, void **, 0x30);
loop_15:
        if (var_r3_2 != NULL) {
            if ((unsigned int) (u32) self < (u32) M2C_FIELD(var_r3_2, u32 *, 0xC)) {
                var_r3_2 = M2C_FIELD(var_r3_2, void **, 0);
                var_r5 = 1;
            } else {
                var_r7 = var_r3_2;
                var_r5 = 0;
                var_r3_2 = M2C_FIELD(var_r3_2, void **, 4);
                var_r6 = 0;
            }
            goto loop_15;
        }
        if (var_r7 != NULL) {
            if ((u32) M2C_FIELD((u32) var_r7, u32 *, 0xC) < (u32) self) {
                goto block_18;
            }
            var_r3_3 = var_r7 + 0xC;
        } else {
block_18:
            sp10 = self;
            sp14 = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1BEC);
            var_r3_3 = (void *) (fn_8_4DA48(temp_r3 + 0x2C, var_r5, var_r6, &sp10) + 0xC);
        }
        M2C_FIELD(var_r3_3, u32 *, 4) = arg2;
    }
}
