#include "types.h"


M2C_UNK fn_80067B58(s16);

void fn_800449EC(void *arg0) {
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDC) >= 0) {
        fn_80067B58(M2C_FIELD(arg0, s16 *, 0xDC));
    }
}
