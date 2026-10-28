#include "types.h"

extern u32 OSDisableInterrupts();
extern void OSRestoreInterrupts(u32);
extern void fn_8014B788(void *);

void fn_8014BA50(u8 *arg0) {
    u32 enabled;

    enabled = OSDisableInterrupts();
    M2C_FIELD(arg0, u32 *, 0x30) = 0;
    M2C_FIELD(arg0, u32 *, 0x34) = 0;
    M2C_FIELD(arg0, u32 *, 0x38) = 0;
    OSRestoreInterrupts(enabled);
    fn_8014B788(arg0);
}
