#include "types.h"

void fn_8001A938(M2C_UNK, M2C_UNK *, s32, s32 *);    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A578;
extern s32 lbl_80385D78;

void fn_8005EBE0(M2C_UNK arg0, s32 arg1) {
    lbl_80385D78 = arg1;
    fn_8001A938(arg0, &lbl_8020A578, 1, &lbl_80385D78);
}
