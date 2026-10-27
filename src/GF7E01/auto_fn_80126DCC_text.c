#include "types.h"

M2C_UNK fn_801047C0();                              /* extern */
extern void *lbl_80386450;

u32 fn_80126DCC(u32 arg0) {
    void *p;

    fn_801047C0();
    p = lbl_80386450;
    if (p != NULL) {
        M2C_FIELD(p, s16 *, 0xE4) = (s16) arg0;
        p = lbl_80386450;
        if ((s32) arg0 > (s16) M2C_FIELD(p, s16 *, 0xE6)) {
            M2C_FIELD(p, s16 *, 0xE6) = (s16) arg0;
        }
    }
    return (u32) p;
}
