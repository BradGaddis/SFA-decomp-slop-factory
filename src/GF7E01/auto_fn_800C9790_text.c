#include "types.h"

s32 fn_801752A4();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D2824;
extern s32 lbl_80386198;
extern s32 lbl_803861A0;

void fn_800C9790(void) {
    s32 temp_r3;
    s32 temp_r6;

    temp_r3 = fn_801752A4();
    temp_r6 = lbl_80386198 - temp_r3;
    lbl_80386198 = temp_r3;
    ((s32 *) &lbl_802D2824)[lbl_803861A0] = temp_r6;
    lbl_803861A0 += 1;
}
