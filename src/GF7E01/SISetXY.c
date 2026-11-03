#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"

u32 SISetXY(u32 x, u32 y);
extern SIControl Si_80263FBC;

u32 SISetXY(u32 x, u32 y) {
    u32 poll;
    BOOL enabled;

    ASSERTMSGLINE(803, x >= 8, "SISetXY(): x is out of range (8 <= x <= 1023).");
    ASSERTMSGLINE(804, x <= 1023, "SISetXY(): x is out of range (8 <= x <= 1023).");
    ASSERTMSGLINE(805, y <= 255, "SISetXY(): y is out of range (0 <= y <= 255).");

    poll = x << 0x10;
    poll |= y << 8;
    enabled = OSDisableInterrupts();
    Si_80263FBC.poll &= 0xFC0000FF;
    Si_80263FBC.poll |= poll;
    poll = Si_80263FBC.poll;
    __SIRegs[0x30 / 4] = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}
