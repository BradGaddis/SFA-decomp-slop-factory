#include "types.h"

M2C_UNK EnableEXI2Interrupts();                              /* extern */

void EnableMetroTRKInterrupts(void) {
    EnableEXI2Interrupts();
}
