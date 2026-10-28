#include "types.h"

typedef u32 (*Fn)(s32, void *, u32);
typedef u32 (*Fn2)(s32);

__declspec(section ".data") extern M2C_UNK lbl_80218AD8;
__declspec(section ".data") extern M2C_UNK lbl_80218AF4;
__declspec(section ".data") extern Fn lbl_80359578;
__declspec(section ".data") extern s32 lbl_8035957C;

void fn_801A73C0(u32 arg0) {
    Fn2 fn2;

    if (arg0 == 0) {
        if (lbl_80359578 != NULL) {
            lbl_80359578(lbl_8035957C, &lbl_80218AD8, 0);
        }
    } else {
        fn2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), Fn2 *, 0x28);
        if (fn2 != NULL) {
            fn2(M2C_FIELD(arg0, s32 *, 4));
        } else if (lbl_80359578 != NULL) {
            lbl_80359578(lbl_8035957C, &lbl_80218AF4, 0);
        }
    }
}
