#include "types.h"

void fn_80198E64(void *arg0, u32 arg1) {
    M2C_FIELD(arg0, u32 *, 0x38) = arg1;
    fn_8019A104(M2C_FIELD(arg0, u32 *, 4), arg1);
}
