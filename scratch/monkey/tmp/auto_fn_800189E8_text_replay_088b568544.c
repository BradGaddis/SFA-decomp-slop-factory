#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029B8D0;
extern s32 lbl_80385C08;
extern s32 lbl_80385C10;
extern s32 lbl_80385C14;
extern s32 lbl_80385C18;
extern s32 lbl_80385C20;
extern s32 lbl_80385C24;
extern s32 lbl_80385C28;

u32 fn_800189E8(u32 arg0) {
    M2C_UNK spC;
    u16 sp8;
    u32 temp_ret;
    u32 var_r29;
    void *temp_r30;

    u8 *sp20;
    u8 *sp44;
    __typeof__(fn_8001A598((s32) arg0, &spC)) __m2c_bw1;
    if ((s32) lbl_80385C18 > 0) {
        goto block_2;
    }
    return -1U;
block_2:
    var_r29 = 0;
    __m2c_bw1 = (fn_8001A598((s32) arg0, &spC));
    fn_8001747C((*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((u32) sp44 != 3) {
        goto block_6;
    }
    temp_r30 = (void *) (lbl_80385C08 + lbl_80385C10);
    temp_ret = fn_8018D050(temp_r30, &lbl_80385C20, &sp8);
    if (temp_ret == 0) {
        goto block_5;
    }
    var_r29 = -1U;
    lbl_80385C28 = 0x80;
    goto block_7;
block_5:
    lbl_80385C24 = M2C_FIELD(temp_r30, s32 *, 0xC);
    fn_8001747C((*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    *((u8 *)&lbl_8029B8D0 + 0x260 + (lbl_80385C14 * 2)) = (s16) M2C_FIELD(&lbl_8029B8D0, s32 *, 0x4CC);
    *((u8 *)&lbl_8029B8D0 + 0x2FC + (sp8 * 2)) = (s16) M2C_FIELD(&lbl_8029B8D0, s32 *, 0x4CC);
    *((u8 *)&lbl_8029B8D0 + 0x398 + (M2C_FIELD(&lbl_8029B8D0, s32 *, 0x4CC) * 4)) = (unsigned char) (temp_r30);
    lbl_80385C10 += (int) sp20;
    lbl_80385C14 += 1;
    goto block_7;
block_6:
    var_r29 = -1U;
    lbl_80385C28 = 0x80;
block_7:
    return var_r29;
}
