#include "types.h"

void fn_800A9104(u8, u32);
void fn_8017B180(void *, void *, void *, void *);
__declspec(section ".data") extern u8 lbl_80235B40;
__declspec(section ".data") extern u8 lbl_802A2D0C;
extern u32 lbl_80385FD8;

void fn_8009FD7C(void) {
    if (lbl_80385FD8 == 0U) {
        fn_800A9104(((u8 *)&lbl_802A2D0C)[6], lbl_80385FD8);
        fn_8017B180(&lbl_80235B40, 0, 0, 0);
    }
}
