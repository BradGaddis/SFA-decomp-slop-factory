#include "types.h"

extern void *lbl_80385FCC;

s16 fn_800A0DEC(void) {
    if ((void *) lbl_80385FCC != NULL) {
        return M2C_FIELD(lbl_80385FCC, s16 *, 0x3E);
    }
    return 0;
}
