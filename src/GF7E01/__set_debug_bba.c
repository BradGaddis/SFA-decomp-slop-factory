#include "types.h"

extern u8 Debug_BBA_80386550;

__declspec(section ".init") void __set_debug_bba_80003140(void) {
    Debug_BBA_80386550 = 1;
}
