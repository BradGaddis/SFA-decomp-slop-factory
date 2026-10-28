#include "types.h"
__declspec(section ".data") extern s32 lbl_80365C58;
void fn_801AF2B8(u32* p) {
    if (p != 0) {
        *p = 0;
        lbl_80365C58 -= 1;
    }
}
