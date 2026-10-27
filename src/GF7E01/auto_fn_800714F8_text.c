#include "types.h"
void fn_80160030(u32);
extern s32 lbl_80385DD0;
extern u32 lbl_80385E48;
extern s32 lbl_80385E4C;
extern s32 lbl_80385E50;
extern s32 lbl_80385E54;
extern s32 lbl_80385E58;
void fn_800714F8(void) {
    if (lbl_80385E48 != 0) {
        fn_80160030(lbl_80385E48);
        lbl_80385E48 = 0;
    }
    lbl_80385DD0 = 0;
    lbl_80385E4C = 0;
    lbl_80385E50 = 0;
    lbl_80385E58 = 0;
    lbl_80385E54 = 0;
}
