#include "types.h"

__declspec(section ".data") extern s8 lbl_80383F78;

void SetUseSerialIO(s8 arg0) {
    lbl_80383F78 = arg0;
}
