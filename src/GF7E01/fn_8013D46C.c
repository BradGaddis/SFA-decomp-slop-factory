#include "types.h"

extern void __DVDStoreErrorCode(u32);
extern void DVDReset(void);
extern void cbForStateError_8013CCC0(s32);
extern void stateCheckID2(s32);
extern void fn_8013BE8C(void *);
extern void fn_8013CE7C(void);
extern s32 executing_803865F8;
extern s32 lbl_8038662C;

void fn_8013D46C(u32 arg0) {
    if (arg0 == 0x10) {
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError_8013CCC0(0);
    } else if (arg0 & 1) {
        lbl_8038662C = 0;
        stateCheckID2(executing_803865F8);
    } else {
        fn_8013BE8C(fn_8013CE7C);
    }
}
