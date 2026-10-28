#include "types.h"

__declspec(section ".data") extern char lbl_8021C5AC[];

u32 OSReport(char *fmt, ...);

void TRK_board_display(u32 arg0) {
    OSReport(lbl_8021C5AC, arg0);
}
