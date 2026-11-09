#include "types.h"

__declspec(section ".data") extern void *lbl_80298300;

void fn_801E61A4(void *arg0) {
    void *m = (void *) lbl_80298300;
    s32 (*fn)(s32, s32);
    s32 ok;

    if (m == NULL) {
        ok = 0;
    } else if (M2C_FIELD(arg0, s32 *, 0) != 1) {
        ok = 0;
    } else if ((void *) M2C_FIELD(arg0, void **, 0x14) == NULL) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok == 1) {
        if (m != NULL) {
            fn = M2C_FIELD(m, s32 (**)(s32, s32), 0x14);
            if (fn != NULL) {
                fn(M2C_FIELD(arg0, s32 *, 0x14), M2C_FIELD(arg0, s32 *, 0xC));
            }
        }
    }
}
