#include "types.h"

__declspec(section ".data") extern void (*lbl_8034C54C)(s32);

void fn_8019A0D8(s32 arg) {
    lbl_8034C54C(arg);
}
