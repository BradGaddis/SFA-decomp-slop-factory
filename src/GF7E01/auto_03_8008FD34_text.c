#include "types.h"

extern void *lbl_80385F18;

s16 fn_8008FD34(void) {
    if ((void *) lbl_80385F18 == NULL) {
        return 0;
    }
    return M2C_FIELD(lbl_80385F18, s16 *, 0x46);
}
