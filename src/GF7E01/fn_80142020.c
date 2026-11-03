#include <dolphin.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>
#include "__si.h"

typedef void (*SPECCallback)(s32, PADStatus*, u32*);

extern u32 AnalogMode;
void DoReset();
extern u32 EnabledBits;
extern PADStatus Origin[4];
void PADEnable(s32 chan);
void PADTypeAndStatusCallback(s32 chan, u32 type);
extern u32 ResettingBits;
extern s32 ResettingChan;
extern u32 Type[4];
extern u32 WaitingBits;

static inline void DoReset();
static inline void PADEnable(s32 chan);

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

static inline void PADEnable(s32 chan) {
    u32 cmd;
    u32 chanBit;
    u32 data[2];

    chanBit = PAD_CHAN0_BIT >> chan;
    EnabledBits |= chanBit;
    SIGetResponse(chan, &data);
    cmd = (AnalogMode | 0x400000);
    SISetCommand(chan, cmd);
    SIEnablePolling(EnabledBits);
}

void fn_80142020(s32 chan, u32 error, OSContext* context) {
    u32 type;
    ASSERTLINE(710, 0 <= ResettingChan && ResettingChan < SI_MAX_CHAN);
    ASSERTLINE(711, chan == ResettingChan);
    ASSERTLINE(713, (Type[chan] & SI_WIRELESS_CONT_MASK) == SI_WIRELESS_CONT && !(Type[chan] & SI_WIRELESS_LITE));
    
    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION)))
    {
        PADEnable(ResettingChan);
        WaitingBits |= PAD_CHAN0_BIT >> ResettingChan;
    }

    DoReset();
}
