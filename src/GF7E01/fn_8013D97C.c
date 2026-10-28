#include "types.h"

extern void cbForStateMotorStopped_8013D9A4(u32 intType);
BOOL DVDLowWaitCoverClose(void (*callback)(u32 intType));

BOOL fn_8013D97C(void) {
    return DVDLowWaitCoverClose(cbForStateMotorStopped_8013D9A4);
}
