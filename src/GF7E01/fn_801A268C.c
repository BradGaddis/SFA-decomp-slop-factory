#include "types.h"

__declspec(section ".data") extern s32 lbl_80350B20;
__declspec(section ".data") extern s32 lbl_80350B24;

void fn_801A268C(s32 arg0) {
    lbl_80350B20 = arg0;
    lbl_80350B24 = arg0;
}
