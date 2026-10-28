#include "types.h"

extern const f32 lbl_80389864;
extern u32 lbl_8038624C;

BOOL fn_800ED024(u8 *arg0) {
    return *(f32 *)(arg0 + 0x10) >= lbl_80389864;
}

u32 fn_800ED040(void) {
    return lbl_8038624C;
}
