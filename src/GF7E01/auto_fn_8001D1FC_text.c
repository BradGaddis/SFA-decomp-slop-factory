#include "types.h"

typedef struct {
    u8 pad[0x16F];
    u8 f0:1;
    u8 f1:1;
    u8 f2:1;
    u8 f3:1;
    u8 f4:1;
    u8 f5:1;
    u8 f6:1;
    u8 f7:1;
} Bits16F;

M2C_UNK fn_8001D2E4();                              /* extern */
M2C_UNK fn_8011424C();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80209AC8;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern s32 lbl_80385C88;
extern const f32 lbl_80386EB8;
extern const f32 lbl_80386EBC;

s32 fn_8001D1FC(void) {
    u8 idx;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) != 5) {
        return -1;
    }
    idx = M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C);
    M2C_FIELD(&lbl_802A2D20, s8 *, 0xA8) = 0;
    if (idx <= 0x1FU) {
        M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = (f32) ((f32) (s8) *((u8 *)&lbl_80209AC8 + idx) / lbl_80386EB8);
    } else {
        M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = (f32) lbl_80386EBC;
    }
    lbl_80385C88 = 6;
    fn_8001D2E4();
    fn_8011424C();
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 0) {
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 8) {
            ((Bits16F *) &lbl_802A2B60)->f6 = 1;
        }
    }
    return 0;
}
