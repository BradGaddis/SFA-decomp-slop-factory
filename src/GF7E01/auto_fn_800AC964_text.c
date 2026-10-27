#include "types.h"

M2C_UNK fn_8003CE84(M2C_UNK *, s32);                /* extern */
M2C_UNK fn_8003CFD0(M2C_UNK *, s32);                /* extern */
M2C_UNK fn_800D3008();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80386070;

void fn_800AC964(void *arg0) {
    fn_800D3008();
    fn_8003CE84(&lbl_802B2900, M2C_FIELD(arg0, s32 *, 0xA0));
    fn_8003CFD0(&lbl_802B2900, M2C_FIELD(arg0, s32 *, 0xA0));
    lbl_80386070 = 0;
}
