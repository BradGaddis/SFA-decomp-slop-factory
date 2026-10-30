#include "types.h"
extern u32 fn_8013D13C();

M2C_UNK DVDReset();                                 /* extern */
u32 cbForStateError_8013CCC0(M2C_UNK);              /* extern */
u32 fn_8013BE8C(u32 (*)(u32));                      /* extern */
u32 fn_8013D1BC();                                  /* extern */

u32 fn_8013D0E0(u32 arg0) {
    if (arg0 == 0x10) {
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        return cbForStateError_8013CCC0(0);
    }
    if (arg0 & 1) {
        return fn_8013D1BC();
    }
    return fn_8013BE8C(fn_8013D13C);
}
