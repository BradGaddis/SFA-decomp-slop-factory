#include "types.h"

__declspec(section ".data") extern s32 lbl_80363598;
__declspec(section ".data") extern s32 lbl_8036359C;

void fn_801AB6E4(s32 arg0, s32 arg1) {
    lbl_80363598 = arg0;
    lbl_8036359C = arg1;
}
