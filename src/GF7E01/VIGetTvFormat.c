#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/si.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"
#include "__os.h"
#include "__vi.h"

extern u32 CurrTvMode_803866AC;
u32 VIGetTvFormat(void);

u32 VIGetTvFormat(void) {
    u32 format;
    BOOL enabled;

    enabled = OSDisableInterrupts();

    switch (CurrTvMode_803866AC) {
    case VI_NTSC:
    case VI_DEBUG:
    case 6:
    case 7:
        format = VI_NTSC;
        break;
    case VI_PAL:
    case VI_DEBUG_PAL:
        format = VI_PAL;
        break;
    case VI_EURGB60:
    case VI_MPAL:
        format = CurrTvMode_803866AC;
        break;
    default:
        ASSERTLINE(2527, FALSE);
    }
    
    OSRestoreInterrupts(enabled);
    return format;
}
