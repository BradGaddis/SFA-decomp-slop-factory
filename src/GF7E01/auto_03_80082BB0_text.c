#include "types.h"

void fn_80082BB0(void *arg0) {
    if ((s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x32C), u8 *, 0x21) != 0) {
        M2C_FIELD(arg0, s8 *, 0x1FE) = 1;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 2;
        M2C_FIELD(arg0, s8 *, 0x367) = 0;
    }
}
