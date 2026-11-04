#include "types.h"

__declspec(section ".data") extern s32 lbl_80365790;
__declspec(section ".data") extern void* lbl_80365794;
__declspec(section ".rodata") extern u8 lbl_80219C38[];

void fn_801AD520(void) {
    if (lbl_80365790 < 1) {
        lbl_80365794 = lbl_80219C38;
        lbl_80365790++;
    }
}
