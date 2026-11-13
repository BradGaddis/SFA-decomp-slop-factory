#include "types.h"

M2C_UNK fn_8001D2E4(M2C_UNK *, M2C_UNK);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385C88;

u32 fn_8001D024(f32 farg0) {
    u16 temp_r3;
    u16 temp_r3_2;
    u16 temp_r3_3;
    u16 temp_r3_4;
    u16 temp_r3_5;
    u32 b0;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) != 5) {
        return -1;
    }
    M2C_FIELD(&lbl_802A2D20, s8 *, 0xA8) = 1;
    M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = farg0;
    lbl_80385C88 = 6;
    fn_8001D2E4(&lbl_802A2D20, 1);
    temp_r3 = M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) | 4;
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = temp_r3;
    temp_r3_2 = temp_r3 | 8;
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = temp_r3_2;
    temp_r3_3 = temp_r3_2 | 0x20;
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = temp_r3_3;
    temp_r3_4 = temp_r3_3 | 0x40;
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = temp_r3_4;
    temp_r3_5 = temp_r3_4 | 0x80;
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = temp_r3_5;
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = (u16) (temp_r3_5 | 0x100);
    if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x184) != 0) {
        fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x184));
    }
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x16F) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x16F) | 2);
    return 0U;
}
