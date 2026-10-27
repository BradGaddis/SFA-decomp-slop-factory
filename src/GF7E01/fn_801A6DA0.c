#include "types.h"

__declspec(section ".data") extern s32 lbl_80358BFC;
__declspec(section ".data") extern u32 lbl_80358C00;
__declspec(section ".data") extern s32 lbl_80358C04;
__declspec(section ".data") extern s32 lbl_80359574;

void fn_801A6DA0(void) {
    fn_801A66B8(lbl_80358C00);
    lbl_80358C00 = 0;
    lbl_80358BFC = -1;
    lbl_80358C04 = 0;
    lbl_80359574 = 0;
}
