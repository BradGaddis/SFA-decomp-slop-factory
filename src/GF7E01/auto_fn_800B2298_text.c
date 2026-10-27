#include "types.h"

u32 fn_800C3AB8(s32);                               /* extern */
M2C_UNK fn_800C3AF8(s32);                           /* extern */
M2C_UNK fn_8017AEF8(M2C_UNK);                       /* extern */
extern void *lbl_80386068;
extern s32 lbl_80386118;

void fn_800B2298(void) {
    if (((void *) lbl_80386068 != NULL) && (fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)) == 0U)) {
        fn_800C3AF8(M2C_FIELD(lbl_80386068, s32 *, 0x3C));
    }
    fn_8017AEF8(0x10100020);
    lbl_80386118 = 0;
}
