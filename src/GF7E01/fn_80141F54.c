#include <dolphin.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>
#include "__si.h"

typedef void (*SPECCallback)(s32, PADStatus*, u32*);

extern u32 BarrelBits;
extern u32 CheckingBits;
extern u32 EnabledBits;
void PADDisable(s32 chan);
extern u32 PendingBits;
void UpdateOrigin(s32 chan);
extern u32 WaitingBits;

static inline void PADDisable(s32 chan);

static inline void PADDisable(s32 chan) {
    BOOL enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    chanBit = PAD_CHAN0_BIT >> chan;
    SIDisablePolling(chanBit);
    EnabledBits &= ~chanBit;
    WaitingBits &= ~chanBit;
    CheckingBits &= ~chanBit;
    PendingBits &= ~chanBit;
    BarrelBits &= ~chanBit;
    OSSetWirelessID(chan, 0);
    OSRestoreInterrupts(enabled);
}

 void fn_80141F54(s32 chan, u32 error, OSContext* context) {
    ASSERTLINE(671, 0 <= chan && chan < SI_MAX_CHAN);
    if (!(EnabledBits & (PAD_CHAN0_BIT >> chan)))
        return;
    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION)))
        UpdateOrigin(chan);
    if (error & SI_ERROR_NO_RESPONSE) {
        PADDisable(chan);
    }
}
