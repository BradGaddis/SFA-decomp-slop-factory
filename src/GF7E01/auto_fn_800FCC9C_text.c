#include "types.h"

extern u8* lbl_803862E8;
extern u8 lbl_802A2B60[];
extern s32 fn_80110754(s32 v);

void fn_800FCC9C(f32 v) {
    if (lbl_803862E8 == NULL) {
        return;
    }
    if (lbl_802A2B60[0x13C] == 0x1E || lbl_802A2B60[0x13C] == 0x1F) {
        *(f32*)(lbl_803862E8 + 0x200) = v;
        return;
    }
    if (fn_80110754(2) == 0) {
        *(f32*)(lbl_803862E8 + 0x200) = v;
    }
}
