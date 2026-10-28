#include "types.h"
extern u32 fn_8013CE7C();

M2C_UNK DVDReset();                                 /* extern */
u32 cbForStateError_8013CCC0(M2C_UNK);              /* extern */
u32 fn_8013BE8C(u32 (*)(u32));                      /* extern */
u32 fn_8013D324();                                  /* extern */
extern s32 lbl_8038662C;

u32 fn_8013D918(u32 arg0) {
    if (arg0 == 0x10) {
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        return cbForStateError_8013CCC0(0);
    }
    if (arg0 & 1) {
        lbl_8038662C = 0;
        return fn_8013D324();
    }
    return fn_8013BE8C(fn_8013CE7C);
}
