#include "types.h"

void fn_8001747C(u8 *fmt, ...);

__declspec(section ".data") extern M2C_UNK lbl_8029BD9C;
extern s32 lbl_80385BDC;
extern s32 lbl_80385BE4;
extern s32 lbl_80385C18;
extern s32 lbl_80385C20;
extern s32 lbl_80385C24;
extern s32 lbl_80385C28;
extern u8 lbl_802099BC[];
extern u8 lbl_802099D0[];

u32 fn_80018B30(u32 arg0) {
    u8 sp8[0x48];
    u8 *base;
    u8 *base2;
    u32 *d;
    u32 *s;
    u32 *d2;
    u32 *s2;
    M2C_UNK *var_r10;
    M2C_UNK *var_r10_2;
    s32 temp_r0;
    s32 temp_r28;
    s32 __attribute__((aligned(16))) temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r30;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r8;
    s32 var_r8_2;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 var_ctr;
    u32 var_ctr_3;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;
    void *temp_r9_5;
    void *temp_r9_6;

    if ((s32) lbl_80385C18 > 0) {
        goto block_2;
    }
    return -1U;
block_2:
    var_r30 = 0;
    fn_8001A598((s32) arg0, sp8);
    fn_8001747C(lbl_802099BC, arg0, *(u32 *) (sp8 + 0x14));
    if ((*(s16 *) (sp8 + 0x38)) != 3) {
        goto block_16;
    }
    if ((s32) lbl_80385C24 == 0) {
        goto block_17;
    }
    temp_r28 = lbl_80385BDC + lbl_80385BE4;
    if ((s32) ((*(u32 *) (sp8 + 0x1C)) + (*(u32 *) (sp8 + 0x24))) <= 0x320000) {
        goto block_6;
    }
    fn_8001B220(lbl_80385C20, temp_r28 + (*(u32 *) (sp8 + 0x1C)), 0x320000 - (*(u32 *) (sp8 + 0x1C)));
    fn_8001B220(lbl_80385C20, temp_r28, (*(u32 *) (sp8 + 0x1C)) + ((*(u32 *) (sp8 + 0x24)) + 0xFFCE0000));
    goto block_7;
block_6:
    fn_8001B220(lbl_80385C20, temp_r28 + (*(u32 *) (sp8 + 0x1C)));
block_7:
    temp_r0 = lbl_80385C24 - (*(u32 *) (sp8 + 0x24));
    lbl_80385C20 += (*(u32 *) (sp8 + 0x24));
    lbl_80385C24 = temp_r0;
    if (temp_r0 > 0) {
        goto block_17;
    }
    fn_8018D11C((s32) (u16) M2C_FIELD(&lbl_8029BD9C, s32 *, 0), 3);
    var_r8 = 0;
    lbl_80385C24 = 0;
    if ((s32) lbl_80385C18 <= 0) {
        goto block_17;
    }
    temp_r4 = lbl_80385C18 - 1;
    base = (u8 *) &lbl_8029BD9C;
    for (var_r8 = 0; var_r8 < temp_r4; var_r8++) {
        d = (u32 *) (base + var_r8 * 0x1C);
        s = (u32 *) (base + (var_r8 + 1) * 0x1C);
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d[4] = s[4];
        d[5] = s[5];
        d[6] = s[6];
    }
    lbl_80385C18 = temp_r4;
block_15:
    lbl_80385C18 = temp_r4;
    goto block_17;
block_16:
    var_r30 = -1;
    lbl_80385C28 = 0x20;
block_17:
    if (var_r30 == 0) {
        goto block_26;
    }
    fn_8001747C(lbl_802099D0, arg0, lbl_80385C28, M2C_FIELD(&lbl_8029BD9C, s32 *, 0x18));
    fn_8001A658(M2C_FIELD(&lbl_8029BD9C, s32 *, 0x18));
    if ((s32) lbl_80385C18 <= 0) {
        goto block_26;
    }
    temp_r4_2 = lbl_80385C18 - 1;
    base2 = (u8 *) &lbl_8029BD9C;
    for (var_r8_2 = 0; var_r8_2 < temp_r4_2; var_r8_2++) {
        d2 = (u32 *) (base2 + var_r8_2 * 0x1C);
        s2 = (u32 *) (base2 + (var_r8_2 + 1) * 0x1C);
        d2[0] = s2[0];
        d2[1] = s2[1];
        d2[2] = s2[2];
        d2[3] = s2[3];
        d2[4] = s2[4];
        d2[5] = s2[5];
        d2[6] = s2[6];
    }
    lbl_80385C18 = temp_r4_2;
block_25:
    lbl_80385C18 = temp_r4_2;
block_26:
    return (u32) var_r30;
}
