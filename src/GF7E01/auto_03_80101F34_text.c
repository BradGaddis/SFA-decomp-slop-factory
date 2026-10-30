#include "types.h"

extern s8* lbl_80386340;

void fn_80101F34(void) {
}

void fn_80101F38(void) {
}

s32 fn_80101F3C(s32 index) {
    if (lbl_80386340 == NULL) {
        return 0;
    }
    if (index < 0 || index >= 4) {
        return 0;
    }
    return lbl_80386340[index + 0x90];
}
