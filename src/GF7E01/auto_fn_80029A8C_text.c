#include "types.h"

M2C_UNK fn_80020318(s32);                           /* extern */
M2C_UNK fn_8015D1C4();                              /* extern */
M2C_UNK fn_8015D25C(s32);                           /* extern */
M2C_UNK fn_8015D974(s32);                           /* extern */

void fn_80029A8C(s32 arg0) {
    fn_8015D1C4();
    fn_80020318(arg0 + 0x80);
    fn_8015D974(arg0 + 0xE0);
    fn_8015D25C(arg0 + 0x40);
}
