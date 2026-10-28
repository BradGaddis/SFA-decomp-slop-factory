#include "types.h"

extern "C" {

extern void (*lbl_8021D248[])(u32, u32);

void fn_8001295C(register u32 arg0, register u32 arg1, register u32 arg2) {
    lbl_8021D248[arg2 & 7](arg0, arg1);
}

}
