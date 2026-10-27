#include "types.h"

extern u8 lbl_8029E460[];

s32 fn_8001CC7C(void) {
    return M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0x88);
}
