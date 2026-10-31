#include "types.h"

M2C_UNK DBInitInterrupts();                              /* extern */

s32 gdev_cc_initinterrupts(void) {
    DBInitInterrupts();
    return 0;
}
