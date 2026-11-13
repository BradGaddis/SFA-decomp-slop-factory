#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s16 lbl_80385D80;

u32 fn_80067828(f32 farg0, f32 farg1, f32 farg2) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 var_f1;
    f32 var_f2;
    s16 *var_r29;
    s32 var_r25;
    u32 var_r26;
    u8 *temp_r27;
    void *temp_r28;
    void *temp_r5;

    var_f1 = farg0;
    var_f2 = farg1;
    temp_f29 = var_f1;
    temp_f30 = var_f2;
    var_r29 = (short *) ((u8 *)&lbl_802B2CD0 + 0x55A0);
    var_r26 = 0;
    var_r25 = 0;
    goto loop_11;
block_1:
    temp_r28 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (*var_r29 * 0x24);
    temp_r27 = (unsigned char *) (*((u8 *)&lbl_802B2CD0 + 0x260 + (M2C_FIELD(temp_r28, s16 *, 0x18) * 4)));
    if (!(temp_r27 == NULL)) {
        return var_r26;
    }
        goto block_10;
        }
        if ((u32) M2C_FIELD(temp_r28, u32 *, 4) == 0U) {
        goto block_4;
        }
        fn_80013454(var_f1, var_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        goto block_7;
        block_4:
        temp_r5 = M2C_FIELD(temp_r28, void **, 8);
        if (temp_r5 == NULL) {
        goto block_6;
        }
        fn_80015884(&sp8, temp_r27 + 0x3C, temp_r5);
        goto block_7;
        block_6:
        sp8 = M2C_FIELD(temp_r27, f32 *, 0x3C);
        spC = M2C_FIELD(temp_r27, f32 *, 0x40);
        sp10 = M2C_FIELD(temp_r27, f32 *, 0x44);
        block_7:
        temp_f1 = sp8 - temp_f29;
        temp_f2 = sp10 - temp_f30;
        sp8 = temp_f1;
        sp10 = temp_f2;
        var_f2 = M2C_FIELD(temp_r27, f32 *, 0x48);
        var_f1 = (temp_f1 * temp_f1) + (temp_f2 * temp_f2);
        temp_f0 = farg2 + var_f2;
        if (!(var_f1 > (temp_f0 * temp_f0))) {
        goto block_9;
        }
        M2C_FIELD(temp_r28, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r28, s16 *, 0x1A);
        M2C_FIELD(temp_r28, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_r28, s16 *, 0x1A) & 0xFFFFF000);
        goto block_10;
        block_9:
        var_r26 += 1;
        block_10:
        var_r29 += 2;
        var_r25 += 1;
        loop_11:
        if (var_r25 < (s16) lbl_80385D80) {
        goto block_1;
}
