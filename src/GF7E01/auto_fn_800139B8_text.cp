#include "types.h"

extern "C" {

extern void (*lbl_8021D2A8[])(u32, u32, u32);

void fn_800139B8(register u32 arg0, register u32 arg1, register u32 arg2,
                 register u32 arg3) {
    lbl_8021D2A8[arg2 & 7](arg0, arg1, arg3);
}

}
