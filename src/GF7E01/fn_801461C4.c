#include "types.h"

extern void fn_80146130(u32);
extern void fn_801485CC(u32);
__declspec(section ".data") extern u32 lbl_802DE940;

void fn_801461C4(u32 arg0) {
    u32 level = OSDisableInterrupts();
    fn_80146130(arg0);
    if (*(u16 *) (arg0 + 0x146) == 1) {
        *(u32 *) (arg0 + 0x20) = 1;
    }
    fn_801485CC(arg0);
    *(u32 *) arg0 = lbl_802DE940;
    lbl_802DE940 = arg0;
    *(u32 *) (arg0 + 0xC) = 0;
    OSRestoreInterrupts(level);
}
