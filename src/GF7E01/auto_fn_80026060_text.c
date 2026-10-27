#include "types.h"

M2C_UNK fn_8015D214(void *);                        /* extern */
M2C_UNK fn_80162108(s32);                           /* extern */

void fn_80026060(u8 *arg0) {
    void *temp_r31;

    temp_r31 = arg0 + 0x40;
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA8) > 0) {
        fn_8015D214(temp_r31);
        fn_80162108(M2C_FIELD(temp_r31, s32 *, 0x68));
    }
}
