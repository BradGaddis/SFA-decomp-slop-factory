#include "types.h"

M2C_UNK DVDReset();                                 /* extern */
M2C_UNK cbForStateError_8013CCC0(M2C_UNK);          /* extern */

void stateTimeout(void) {
    __DVDStoreErrorCode(0x01234568U);
    DVDReset();
    cbForStateError_8013CCC0(0);
}
