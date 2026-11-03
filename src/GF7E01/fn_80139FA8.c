#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"

extern u32 Type_80263FD0[4];

u32 fn_80139FA8(s32 chan) {
    BOOL enabled;
    u32 sr;
    int chanShift;

    enabled = OSDisableInterrupts();
    sr = __SIRegs[SI_STATUS_IDX];
    chanShift = (3 - chan) * 8;
    sr >>= chanShift;

    if ((sr & 8) != 0) {
        if ((Type_80263FD0[chan] & SI_ERROR_BUSY) == 0) {
            Type_80263FD0[chan] = 8;
        }
    }

    OSRestoreInterrupts(enabled);
    return sr;
}
