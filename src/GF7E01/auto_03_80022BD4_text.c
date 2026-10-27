#include "types.h"

void *fn_80022BD4(void *arg0) {
    if ((arg0 == NULL) || !(M2C_FIELD(arg0, u8 *, 5) & 0x40)) {
        return NULL;
    }
    return arg0;
}
