#include "types.h"
extern void __DVDStoreErrorCode(u32);
extern void DVDReset(void);
extern void cbForStateError_8013CCC0(s32);
extern void DVDLowStopMotor(void *);
extern volatile u32 __DIRegs[] : 0xCC006000;

void fn_8013D13C(u32 intType) {
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError_8013CCC0(0);
        return;
    }
    if (intType & 2) {
        __DVDStoreErrorCode(0x01234567);
        DVDLowStopMotor(&cbForStateError_8013CCC0);
        return;
    }
    __DVDStoreErrorCode(__DIRegs[8]);
    DVDLowStopMotor(&cbForStateError_8013CCC0);
}
