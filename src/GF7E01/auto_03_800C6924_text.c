#include "types.h"

extern u8* lbl_80386150;

void fn_800C6924(f32 arg0) {
    f32 v;

    if (lbl_80386150 == NULL) {
        return;
    }
    v = 1.2f * arg0;
    *(f32*)(lbl_80386150 + 0x44) = v;
    if (!(v > 1.0f)) {
        return;
    }
    *(f32*)(lbl_80386150 + 0x44) = 1.0f;
}
