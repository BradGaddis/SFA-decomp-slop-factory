#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"


void fn_8013A024(s32 chan, u32 command) {
    ASSERTMSGLINE(752, (chan >= 0) && (chan < 4), "fn_8013A024(): invalid channel.");
    __SIRegs[chan* 3] = command;
}
