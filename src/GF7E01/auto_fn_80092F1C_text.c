#include "types.h"

M2C_UNK fn_80011CCC(M2C_UNK *, s32);                /* extern */
M2C_UNK fn_8015D214(M2C_UNK *);                     /* extern */
M2C_UNK fn_80162418(s32, M2C_UNK *, f32);           /* extern */
M2C_UNK fn_80166408(s32, s32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802CAE80;
__declspec(section ".data") extern M2C_UNK lbl_802CAFF0;
__declspec(section ".data") extern M2C_UNK lbl_802CD590;
extern s32 lbl_80385F64;

s32 fn_80092F1C(s32 arg0, s32 arg1, s32 arg2, f32 farg0) {
    if ((arg1 >= 0) && (arg1 < (s32) lbl_80385F64)) {
        fn_80011CCC(&lbl_802CD590, arg2);
        fn_8015D214(&lbl_802CD590);
        fn_80166408(arg0, *(u32 *)((u8 *)&lbl_802CAE80 + (arg1 * 4)));
        fn_80162418(arg0, &lbl_802CAFF0, farg0);
    }
    return 0;
}
