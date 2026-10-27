#include "types.h"

M2C_UNK fn_80160030(u32);                           /* extern */
extern u32 lbl_80385F50;
extern s32 lbl_80385F54;
extern s32 lbl_80385F58;
extern u32 lbl_80385F5C;
extern s32 lbl_80385F60;
extern s32 lbl_80385F64;
extern s32 lbl_80385F68;
extern s32 lbl_80385F6C;

void fn_800956EC(void) {
    if ((u32) lbl_80385F50 != 0U) {
        fn_80160030(lbl_80385F50);
        lbl_80385F50 = 0U;
        lbl_80385F58 = 0;
        lbl_80385F54 = 0;
    }
    if ((u32) lbl_80385F5C != 0U) {
        fn_80160030(lbl_80385F5C);
        lbl_80385F5C = 0U;
        lbl_80385F68 = 0;
        lbl_80385F64 = 0;
        lbl_80385F60 = 0;
        lbl_80385F6C = 0;
    }
}
