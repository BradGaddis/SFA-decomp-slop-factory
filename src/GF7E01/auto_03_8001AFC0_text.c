#include "types.h"

extern void *lbl_80385C70;

void fn_8001AFC0(void) {
    lbl_80385C70 = NULL;
}

u16 fn_8001AFCC(void) {
    return M2C_FIELD(lbl_80385C70, u16 *, 8);
}
