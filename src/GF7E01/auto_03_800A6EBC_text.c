#include "types.h"

extern u8 lbl_802D1920[];

s32 fn_800A6EBC(void) {
    return (*(s32 *)lbl_802D1920);
}

void fn_800A6ECC(s32 arg0) {
    (*(s32 *)lbl_802D1920) = arg0;
}
