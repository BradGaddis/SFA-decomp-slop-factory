#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80333EE8;

void fn_80192BD4(void *arg0) {
    *((u32 *) ((u8 *) &lbl_80333EE8 + (M2C_FIELD(arg0, s32 *, 0x18) * 0x68))) = 0;
}
