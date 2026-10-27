#include "types.h"

extern u8 lbl_802D1920[];

void fn_800A70E4(s8 arg0) {
    M2C_FIELD(&(*(M2C_UNK *)lbl_802D1920), s8 *, 0x26) = arg0;
}
