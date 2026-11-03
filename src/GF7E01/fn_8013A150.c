#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"

extern SIControl Si_80263FBC;

u32 fn_8013A150(u32 poll) {
    BOOL enabled;

    ASSERTMSGLINE(908, (poll & 0x0FFFFFFF) == 0, "fn_8013A150(): invalid chan bit(s).");
    if (poll == 0) {
        return Si_80263FBC.poll;
    }

    enabled = OSDisableInterrupts();
    poll = poll >> 24;
    poll &= 0xF0;
    ASSERTLINE(921, poll);
    poll = Si_80263FBC.poll & ~poll;
    __SIRegs[0x30 / 4] = poll;
    Si_80263FBC.poll = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}
