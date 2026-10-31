#include "types.h"

void TRKDestructEvent(void *arg0, u32 arg1) {
    TRKReleaseBuffer(M2C_FIELD(arg0, u32 *, 8), arg1);
}
