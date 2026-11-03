/* Pad.c: shipped SDK source, reproduced as the retail object fn_80141E90.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define PADOriginCallback fn_80141E90
#define UpdateOrigin fn_80141CEC

#include <dolphin.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>
#include "__si.h"

static void DoReset();
static void PADEnable(s32 chan);
static void UpdateOrigin(s32 chan);
extern s32 ResettingChan;
extern u32 ResettingBits;
extern PADStatus Origin[4];
extern void PADTypeAndStatusCallback(s32 chan, u32 type);
extern u32 EnabledBits;
extern u32 AnalogMode;
extern u32 XPatchBits;
extern void UpdateOrigin(s32 chan);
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


void PADOriginCallback(s32 chan, u32 error, OSContext* context) {
    ASSERTLINE(641, 0 <= ResettingChan && ResettingChan < SI_MAX_CHAN);
    ASSERTLINE(642, chan == ResettingChan);

    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION)))
    {
        UpdateOrigin(ResettingChan);
        PADEnable(ResettingChan);
    }

    DoReset();
}
