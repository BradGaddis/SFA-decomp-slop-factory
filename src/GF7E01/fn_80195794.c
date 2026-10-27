#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80335F60;

void fn_80195794(s32 arg0) {
    M2C_FIELD(&lbl_80335F60, s32 *, 0x38) = arg0;
    M2C_FIELD(&lbl_80335F60, s32 *, 0xE0) = arg0;
}
