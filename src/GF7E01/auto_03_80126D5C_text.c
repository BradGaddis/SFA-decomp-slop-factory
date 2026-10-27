#include "types.h"

extern void *lbl_80386450;

void *fn_80126D5C(void) {
    return lbl_80386450;
}

u8 fn_80126D64(void) {
    if ((void *) lbl_80386450 == NULL) {
        return 0U;
    }
    return M2C_FIELD(lbl_80386450, u8 *, 0xC4);
}

s32 fn_80126D80(void) {
    if ((void *) lbl_80386450 == NULL) {
        return -1;
    }
    return M2C_FIELD(lbl_80386450, s32 *, 0x494);
}

void fn_80126D9C(s32 arg0) {
    if ((void *) lbl_80386450 != NULL) {
        M2C_FIELD(lbl_80386450, s32 *, 0x494) = arg0;
    }
}

s16 fn_80126DB0(void) {
    if ((void *) lbl_80386450 != NULL) {
        return M2C_FIELD(lbl_80386450, s16 *, 0xE4);
    }
    return 0;
}
