#include "types.h"

M2C_UNK ReserveEXI2Port();                          /* extern */
M2C_UNK TRKSwapAndGo();                             /* extern */
M2C_UNK TRKTargetSetStopped(M2C_UNK);               /* extern */
M2C_UNK UnreserveEXI2Port();                        /* extern */

s32 TRKTargetContinue(void) {
    TRKTargetSetStopped(0);
    UnreserveEXI2Port();
    TRKSwapAndGo();
    ReserveEXI2Port();
    return 0;
}
