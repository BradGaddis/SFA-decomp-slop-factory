#include "types.h"

extern "C" {

extern void (*lbl_8021D288[])(u32, u32);

u32 fn_80011D4C(register u32 arg0, register u32 arg1, u32 arg2) {
    lbl_8021D288[arg2 & 7](arg0, arg1);
    return arg1;
}

}
