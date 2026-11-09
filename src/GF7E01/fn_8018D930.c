#include "types.h"

typedef struct Unk_8018D930 {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[0x82];
    s32 unk94;
    u8 pad98[0x7C];
} Unk_8018D930;

extern Unk_8018D930 lbl_80328460[8];
extern s32 lbl_80386B30;

s32 fn_8018D930(s32 num) {
    s32 i;

    if (num > 8) {
        return 0x80000000;
    }
    /* The store goes through a cast so the loop bound below is a fresh load of
     * the global (type-based CSE would otherwise hand the parameter straight to
     * the remainder loop and drop retail's reload word). */
    *((s32 *) &lbl_80386B30) = num;
    for (i = 0; i < lbl_80386B30; i++) {
        lbl_80328460[i].unk10 = 0;
        lbl_80328460[i].unk94 = -1;
    }
    return 0;
}
