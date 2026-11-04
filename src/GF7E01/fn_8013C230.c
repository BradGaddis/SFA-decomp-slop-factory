#include "types.h"

extern s32 StopAtNextInt_80386590;
extern s32 lbl_803865B0;

s32 fn_8013C230(void) {
    StopAtNextInt_80386590 = 1;
    lbl_803865B0 = 1;
    return 1;
}
