#include <dolphin.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>
#include "__si.h"

extern u32 BarrelBits;
extern u32 CheckingBits;
void DoReset();
extern u32 EnabledBits;
extern PADStatus Origin[4];
int PADReset(u32 mask);
void PADTypeAndStatusCallback(s32 chan, u32 type);
extern u32 PendingBits;
extern u32 RecalibrateBits;
extern u32 ResettingBits;
extern s32 ResettingChan;
extern u32 WaitingBits;

static inline void DoReset();

static inline void DoReset() {
    u32 chanBit;

    ResettingChan = __cntlzw(ResettingBits);
    if (ResettingChan != 32) {
        ASSERTLINE(559, 0 <= ResettingChan && ResettingChan < SI_MAX_CHAN);
        chanBit = (PAD_CHAN0_BIT >> ResettingChan);
        ResettingBits &= ~chanBit;
        
        memset(&Origin[ResettingChan], 0, sizeof(PADStatus));
        SIGetTypeAsync(ResettingChan, PADTypeAndStatusCallback);
    }
}

BOOL fn_80142674(u32 mask) {
    BOOL enabled;
    u32 disableBits;

    ASSERTMSGLINE(939, !(mask & 0x0FFFFFFF), "PADReset(): invalid mask");
    enabled = OSDisableInterrupts();

    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    disableBits = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
    BarrelBits &= ~mask;

    if (!(__gUnknown800030E3 & 0x40)) {
        RecalibrateBits |= mask;
    }

    SIDisablePolling(disableBits);
    if (ResettingChan == 32)
        DoReset();

    OSRestoreInterrupts(enabled);
    return 1;
}
