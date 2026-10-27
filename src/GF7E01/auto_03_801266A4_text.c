#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern s16 *lbl_80386450;

s16 fn_801266A4(s32 arg0) {
    if (lbl_80386450 == 0) {
        return 0;
    }
    return lbl_80386450[0x74 + arg0];
}

s32 fn_801266C8(s32 *arg0, s32 *arg1, f32 *arg2, f32 *arg3) {
    if (lbl_80386450 == 0) {
        return 0;
    }
    *arg0 = (s32) M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0);
    *arg1 = (s32) M2C_FIELD(&lbl_802A2D20, s16 *, 0xD2);
    *arg2 = M2C_FIELD(&lbl_802A2D20, f32 *, 0xD4);
    *arg3 = M2C_FIELD(&lbl_802A2D20, f32 *, 0xD8);
    return 1;
}
