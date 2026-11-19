#include "types.h"

extern u8 Debug_BBA_80386550;

__declspec(section ".init") u8 __get_debug_bba_8000314C(void) {
    return Debug_BBA_80386550;
}
