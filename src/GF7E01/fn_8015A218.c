#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void fn_8015A218(void) {
    u32 reg0;
    u32 reg1;

    CHECK_GXBEGIN(1755, "fn_8015A218");
    reg0 = 0x66001000;
    reg1 = 0x66001100;
    __GXFlushTextureState();
    GX_WRITE_RAS_REG(reg0);
    GX_WRITE_RAS_REG(reg1);
    __GXFlushTextureState();
}
