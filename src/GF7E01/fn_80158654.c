#include <stddef.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"


void fn_80158654(void) {
    GX_WRITE_RAS_REG(__GXData->genMode);
    __GXData->bpSentNot = 0;
}
