#include "types.h"

M2C_UNK PPCHalt();                                  /* extern */

void _ExitProcess(void) {
    PPCHalt();
}
