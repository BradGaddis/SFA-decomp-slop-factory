#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
__declspec(section ".data") extern s16 lbl_802B8270;
extern s16 lbl_80385D80;

u32 fn_80067728(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 *var_r8;
    s16 temp_r0_2;
    s16 temp_r7;
    s16 temp_r7_2;
    s16 var_ctr_2;
    s16 var_r4;
    s32 temp_r6;
    u32 temp_r0;
    u32 var_ctr;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;
    void *temp_r9_5;
    void *temp_r9_6;
    void *temp_r9_7;
    void *temp_r9_8;
    void *temp_r9_9;

    var_r8 = &lbl_802B8270;
    var_r4 = lbl_80385D80;
    if ((s16) lbl_80385D80 > 0) {
        temp_r0 = (u32) lbl_80385D80 >> 3U;
        *((s32 *) &var_ctr) = temp_r0;
        if (temp_r0 != 0) {
            do {
                temp_r9 = (u8 *)&lbl_802B3A70 + (M2C_FIELD(var_r8, s16 *, 0) * 0x24);
                M2C_FIELD(temp_r9, s16 *, 0x1A) = (s16) M2C_FIELD(temp_r9, s16 *, 0x1E);
                temp_r9_2 = (u8 *)&lbl_802B3A70 + (M2C_FIELD(var_r8, s16 *, 2) * 0x24);
                M2C_FIELD(temp_r9_2, s16 *, 0x1A) = (s16) M2C_FIELD(temp_r9_2, s16 *, 0x1E);
                temp_r9_3 = (u8 *)&lbl_802B3A70 + (M2C_FIELD(var_r8, s16 *, 4) * 0x24);
                M2C_FIELD(temp_r9_3, s16 *, 0x1A) = (s16) M2C_FIELD(temp_r9_3, s16 *, 0x1E);
                temp_r9_4 = (u8 *)&lbl_802B3A70 + (M2C_FIELD(var_r8, s16 *, 6) * 0x24);
                M2C_FIELD(temp_r9_4, s16 *, 0x1A) = (s16) M2C_FIELD(temp_r9_4, s16 *, 0x1E);
                temp_r9_5 = (u8 *)&lbl_802B3A70 + (M2C_FIELD(var_r8, s16 *, 8) * 0x24);
                M2C_FIELD(temp_r9_5, s16 *, 0x1A) = (s16) M2C_FIELD(temp_r9_5, s16 *, 0x1E);
                temp_r9_6 = (u8 *)&lbl_802B3A70 + (M2C_FIELD(var_r8, s16 *, 0xA) * 0x24);
                temp_r6 = M2C_FIELD(var_r8, s16 *, 0xC) * 0x24;
                temp_r0_2 = M2C_FIELD(temp_r9_6, s16 *, 0x1E);
                temp_r7 = M2C_FIELD(var_r8, s16 *, 0xE);
                var_r8 += 0x10;
                M2C_FIELD(temp_r9_6, s16 *, 0x1A) = temp_r0_2;
                temp_r9_7 = (u8 *)&lbl_802B3A70 + temp_r6;
                M2C_FIELD(temp_r9_7, s16 *, 0x1A) = (s16) M2C_FIELD(temp_r9_7, s16 *, 0x1E);
                temp_r9_8 = (u8 *)&lbl_802B3A70 + (temp_r7 * 0x24);
                M2C_FIELD(temp_r9_8, s16 *, 0x1A) = (s16) M2C_FIELD(temp_r9_8, s16 *, 0x1E);
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_4;
            }
            /* Duplicate return node #8. Try simplifying control flow for better match */
            return (u32) lbl_80385D80;
        }
block_4:
        var_ctr_2 = var_r4;
        do {
            temp_r7_2 = *var_r8;
            var_r8 += 2;
            temp_r9_9 = (u8 *)&lbl_802B3A70 + (temp_r7_2 * 0x24);
            M2C_FIELD(temp_r9_9, s16 *, 0x1A) = (s16) M2C_FIELD(temp_r9_9, s16 *, 0x1E);
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
        return (u32) lbl_80385D80;
    }
    return (u32) lbl_80385D80;
}
