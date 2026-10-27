#include "types.h"

M2C_UNK fn_80160030(u32);                           /* extern */
extern u32 lbl_80386390;
extern s32 lbl_8038639C;
extern s32 lbl_803863A0;
extern s32 lbl_803863A4;

void fn_80109004(void) {
    if ((u32) lbl_80386390 != 0U) {
        fn_80160030(lbl_80386390);
        lbl_80386390 = 0U;
        lbl_8038639C = 0;
        lbl_803863A0 = 0;
        lbl_803863A4 = 0;
    }
}
