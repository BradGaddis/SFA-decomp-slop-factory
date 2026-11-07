#include "types.h"

__declspec(section ".data") extern s32 lbl_8034FC0C;
__declspec(section ".data") extern u8 lbl_8034FC18;

void fn_801A0FF0(void) {
    u8 *var_r31;
    s32 var_r30;

    if (fn_801AA8C0((u32) &lbl_8034FC0C) != 0) {
        var_r30 = 0;
        var_r31 = &lbl_8034FC18;
        do {
            if ((s32) *var_r31 == 1) {
                fn_801A106C((u32) var_r31);
            }
            var_r30 += 1;
            var_r31 += 0x60;
        } while (var_r30 < 0x28);
        lbl_8034FC0C = 0;
    }
}
