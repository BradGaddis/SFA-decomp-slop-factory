#include "types.h"

s32 fn_8001D1C4();                                  /* extern */
M2C_UNK fn_800472AC(void *);                        /* extern */
M2C_UNK fn_80047C28(void *);                        /* extern */
M2C_UNK fn_8004827C(void *);                        /* extern */
s32 fn_80090D98(s32);                                  /* extern */
s32 fn_80091020(s32, f32);                          /* extern */
extern f32 lbl_80387918;

void fn_800512C4(void *arg0) {
    if (((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s32 *, 0xA4) >= 0) && (fn_80090D98(M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s32 *, 0xA4)) != 0)) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s32 *, 0xA4) = fn_80091020(M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s32 *, 0xA4), lbl_80387918);
    }
    if (fn_8001D1C4() != 0) {
        fn_80047C28(arg0);
    }
    fn_8004827C(arg0);
    fn_800472AC(arg0);
}
