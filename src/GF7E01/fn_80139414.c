#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"

extern SIPacket Packet_802DE3B0[4];
extern SIControl Si_80263FBC;

BOOL fn_80139414(s32 chan) {
    return Packet_802DE3B0[chan].chan != -1 || Si_80263FBC.chan == chan;
}
