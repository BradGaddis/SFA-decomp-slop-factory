#include "types.h"

extern void *lbl_803863D8;
extern const f32 lbl_8038A1D4;

void fn_8010C758(void) {
    if ((void *) lbl_803863D8 != NULL) {
        M2C_FIELD(lbl_803863D8, s32 *, 0x90) = 0;
        M2C_FIELD(lbl_803863D8, s32 *, 0x94) = 0;
        M2C_FIELD(lbl_803863D8, s32 *, 0x98) = 0;
        M2C_FIELD(lbl_803863D8, f32 *, 0x9C) = (f32) lbl_8038A1D4;
    }
}
