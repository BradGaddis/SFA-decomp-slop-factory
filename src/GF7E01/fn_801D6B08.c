#include "types.h"

s32 fn_801CEA44();
s32 fn_801CEB3C(u32, u32);
s32 fn_801DB198(void *, u32, u32, void *, u32);
__declspec(section ".data") extern void (*lbl_8037EEC8)(void *, u32);

s32 fn_801D6B08(void *arg0, u32 *arg1) {
    s32 res;

    *arg1 = 0;
    if (fn_801CEA44() != 0) {
        return fn_801CEB3C(0, 0xFF000136);
    }
    res = fn_801DB198(arg0, 6, 0xB, arg1, 0);
    if (*arg1 != 0) {
        M2C_FIELD(arg0, u32 *, 0x968) = 1;
    }
    if (lbl_8037EEC8 != NULL) {
        lbl_8037EEC8(arg0, *arg1);
    }
    return res;
}
