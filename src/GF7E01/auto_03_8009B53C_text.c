#include "types.h"

extern s8 lbl_80385E10;
extern void *lbl_80385FA8;

void fn_8009B53C(void *arg0) {
    if ((void *) lbl_80385FA8 != NULL) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x122) == 0) {
            M2C_FIELD(lbl_80385FA8, s16 *, 0x14C) = (s16) (M2C_FIELD(lbl_80385FA8, s16 *, 0x14C) - 1);
        }
        lbl_80385E10 = (s8) M2C_FIELD(lbl_80385FA8, s16 *, 0x14C);
    }
}
