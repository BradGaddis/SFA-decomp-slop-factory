#include "types.h"

__declspec(section ".data") extern s32 (*lbl_80359578)(s32);
__declspec(section ".data") extern s32 lbl_8035957C;

void fn_801A8044(void) {
    if (lbl_80359578 != 0) {
        lbl_80359578(lbl_8035957C);
    }
}
