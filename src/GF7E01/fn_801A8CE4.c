#include "types.h"

__declspec(section ".data") extern volatile s32 lbl_8035E220;
__declspec(section ".data") extern u32 lbl_8035E224;

void fn_801A8CE4(void) {
    lbl_8035E220--;
    if (lbl_8035E220 == 0) {
        OSRestoreInterrupts(lbl_8035E224);
    }
}
