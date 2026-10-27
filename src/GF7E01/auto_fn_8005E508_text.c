#include "types.h"


M2C_UNK fn_80160030(s32);
__declspec(section ".data") extern M2C_UNK lbl_80229100;

s32 fn_8005E508(s32 arg0) {
    if (((u32 *)&lbl_80229100)[arg0] == 0U) {
        return 0;
    }
    fn_80160030(((u32 *)&lbl_80229100)[arg0]);
    ((u32 *)&lbl_80229100)[arg0] = 0;
    return 1;
}
