#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D28C0;

u32 fn_800D6470(u32 arg0, void *arg1) {
    arg1 = arg1 ? arg1 : (void *) &lbl_802D28C0;
    M2C_FIELD(arg0, void **, 0xE4) = arg1;
    return fn_800D5E48(arg0);
}
