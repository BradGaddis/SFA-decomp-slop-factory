#include "types.h"

extern M2C_UNK fn_80135B44(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80299748;
extern s32 lbl_80385BA0;
extern volatile $s32 $lbl_80385BA4;
extern s32 lbl_80385BA8;
extern M2C_UNK lbl_80385BAC;
extern M2C_UNK lbl_80385BB4;
extern M2C_UNK lbl_80385BBC;
extern s16 lbl_80385BC2;
extern s16 lbl_80385BC4;
extern f32 lbl_80385BC8;
extern const f32 lbl_80386D30;
extern const M2C_UNK lbl_80386D34;

void fn_800167FC(void) {
    void *temp_r10;
    void *temp_r7;

    temp_r10 = (u8 *)&lbl_80299748 + 0xEF0;
    M2C_FIELD(&lbl_80299748, s16 *, 0xEF0) = 1;
    temp_r7 = (u8 *)&lbl_80299748 + 0x290;
    M2C_FIELD(temp_r10, s16 *, 2) = 1;
    M2C_FIELD(temp_r10, s16 *, 4) = 1;
    M2C_FIELD(temp_r10, s16 *, 6) = 1;
    M2C_FIELD(temp_r10, s16 *, 8) = 1;
    M2C_FIELD(temp_r10, s16 *, 0xA) = 1;
    M2C_FIELD(temp_r10, s16 *, 0xC) = 1;
    M2C_FIELD(temp_r10, s16 *, 0xE) = 1;
    M2C_FIELD(temp_r10, s16 *, 0x10) = 1;
    M2C_FIELD(temp_r10, s16 *, 0x12) = 1;
    lbl_80385BC2 = 0;
    lbl_80385BA0 = 0;
    lbl_80385BA4 = 0;
    lbl_80385BA8 = 0;
    lbl_80385BC8 = lbl_80386D30;
    lbl_80385BC4 = 0;
    M2C_FIELD(&lbl_80385BAC, s16 *, 0) = 0;
    M2C_FIELD(&lbl_80299748, s16 *, 0x290) = 0;
    M2C_FIELD(&lbl_80385BB4, s16 *, 0) = 0;
    M2C_FIELD(&lbl_80385BBC, s16 *, 0) = 0;
    M2C_FIELD(&lbl_80385BAC, s16 *, 2) = 0;
    M2C_FIELD(temp_r7, s16 *, 0x20) = 0;
    M2C_FIELD(&lbl_80385BB4, s16 *, 2) = 0;
    M2C_FIELD(&lbl_80385BBC, s16 *, 2) = 0;
    M2C_FIELD(&lbl_80385BAC, s16 *, 4) = 0;
    M2C_FIELD(temp_r7, s16 *, 0x40) = 0;
    M2C_FIELD(&lbl_80385BB4, s16 *, 4) = 0;
    M2C_FIELD(&lbl_80385BBC, s16 *, 4) = 0;
    fn_80135B44((u8 *)&lbl_80299748 + 0x260, &lbl_80386D34, &lbl_80385BBC, &lbl_80385BB4, temp_r7, &lbl_80385BAC, 0, temp_r10);
    fn_80135B70((u32) ((u8 *)&lbl_80299748 + 0x260));
    return;
}
