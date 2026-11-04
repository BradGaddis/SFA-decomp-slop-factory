#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"


void GetTypeCallback_8013A54C(s32 chan, u32 error, OSContext* context);
u32 SIGetType(s32 chan);
extern SIControl Si_80263FBC;
extern u32 Type_80263FD0[4];
extern OSTime TypeTime_802DE4D0[4];

u32 SIGetType(s32 chan) {
    static u32 cmdTypeAndStatus;
    BOOL enabled;
    u32 type;
    OSTime diff;

    enabled = OSDisableInterrupts();
    ASSERTLINE(1243, 0 <= chan && chan < SI_MAX_CHAN);
    type = Type_80263FD0[chan];
    diff = __OSGetSystemTime() - TypeTime_802DE4D0[chan];
    if ((Si_80263FBC.poll & (0x80 >> chan)) != 0) {
        if (type != 8) {
            TypeTime_802DE4D0[chan] = __OSGetSystemTime();
            OSRestoreInterrupts(enabled);
            return type;
        }

        type = Type_80263FD0[chan] = SI_ERROR_BUSY;
    } else {
        if (diff <= OSMillisecondsToTicks(50) && type != 8) {
            OSRestoreInterrupts(enabled);
            return type;
        }

        if (diff <= OSMillisecondsToTicks(75)) {
            Type_80263FD0[chan] = SI_ERROR_BUSY;
        } else {
            type = Type_80263FD0[chan] = SI_ERROR_BUSY;
        }
    }

    TypeTime_802DE4D0[chan] = __OSGetSystemTime();
    SITransfer(chan, &cmdTypeAndStatus, 1, &Type_80263FD0[chan], 3, &GetTypeCallback_8013A54C, OSMicrosecondsToTicks(65));
    OSRestoreInterrupts(enabled);
    return type;
}
