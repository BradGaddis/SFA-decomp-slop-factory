#include "types.h"

extern u8 *lbl_80385D70;

void *fn_8005751C(void) {
    if ((void *) lbl_80385D70 != NULL) {
        return lbl_80385D70 + M2C_FIELD(lbl_80385D70, s32 *, 4);
    }
    return NULL;
}
