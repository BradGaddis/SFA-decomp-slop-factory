#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"

u32 SIGetType(s32 chan);
extern u32 Type_80263FD0[4];
extern SITypeCallback lbl_802DE510[4][4];

u32 fn_8013A9A8(s32 chan, SITypeCallback callback) {
    BOOL enabled;
    u32 type;
    int i;

    enabled = OSDisableInterrupts();
    type = SIGetType(chan);

    if ((Type_80263FD0[chan] & SI_ERROR_BUSY) != 0) {
        for (i = 0; i < SI_MAX_TYPE; i++) {
            if (lbl_802DE510[chan][i] == callback) {
                break;
            }

            if (lbl_802DE510[chan][i] == 0) {
                lbl_802DE510[chan][i] = callback;
                break;
            }
        }

        ASSERTLINE(1324, i < SI_MAX_TYPE);
    } else {
        (*callback)(chan, type);
    }

    OSRestoreInterrupts(enabled);
    return type;
}
