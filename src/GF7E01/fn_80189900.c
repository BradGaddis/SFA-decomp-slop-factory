#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80295DE8;
extern s32 lbl_80386AF8;

void fn_80189900(u32 arg0, u32 arg1) {
    lbl_80386AF8 = ((u32 *) &lbl_80295DE8)[arg0];
    fn_8015BA04(arg0, arg1);
}
