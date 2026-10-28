#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215CF0;
extern u8 lbl_80386940;
extern u32 lbl_80386A98;

void fn_801F75F0(void *, u32, ...);

u32 fn_80160A74(u32 arg0, u32 arg1) {
    if (fn_80169320(arg1) != 0U) {
        return 0U;
    }
    if (fn_80169290(arg0, arg1) == 0U) {
        return -1U;
    }
    if ((fn_80160484(arg0) != 0U) && ((s8) lbl_80386940 != 0)) {
        fn_801F75F0(&lbl_80215CF0, arg1);
    }
    if (lbl_80386A98 == 0U) {
        fn_80162078(arg1);
    }
    return 1U;
}
