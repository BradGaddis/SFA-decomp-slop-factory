#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217270;

u32 nandIsPrivatePath(u32 arg0) {
    return memcmp(arg0, (u32) &lbl_80217270, 4U) == 0;
}
