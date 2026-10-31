#include "types.h"

extern void *__cpReg;

void GXClearGPMetric(void) {
    M2C_FIELD(__cpReg, s16 *, 4) = 4;
}
