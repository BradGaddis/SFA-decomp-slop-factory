#include "types.h"

M2C_UNK DVDLowStopMotor(u32 (*)(u32));              /* extern */

extern u32 fn_8013D1E4(u32);
void fn_8013D1BC(void) {
    DVDLowStopMotor(fn_8013D1E4);
}
