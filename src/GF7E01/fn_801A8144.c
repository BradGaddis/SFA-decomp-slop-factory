#include "types.h"

__declspec(section ".data") extern u32 lbl_80359A00;
__declspec(section ".data") extern s32 lbl_80359A04;

void fn_801A8144(u32 arg0, u32 arg1) {
    if (arg0 == 0) {
        lbl_80359A00 = 0;
        lbl_80359A04 = 0;
        return;
    }
    lbl_80359A00 = arg0;
    lbl_80359A04 = arg1;
}
