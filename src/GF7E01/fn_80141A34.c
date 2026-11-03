#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/si.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"
#include "__os.h"
#include "__vi.h"

u32 fn_80141A34(void) {
    u32 dtvStatus;
    BOOL enabled = OSDisableInterrupts();

    dtvStatus = __VIRegs[55] & 3;
    OSRestoreInterrupts(enabled);
    return dtvStatus & 1;
}
