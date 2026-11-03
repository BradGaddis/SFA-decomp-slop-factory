#include <dolphin.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>
#include "__si.h"
#define ResetFunctionInfo lbl_80264CB8


typedef void (*SPECCallback)(s32, PADStatus*, u32*);

struct __wf_shim_0 {
    u8 _pad_CmdProbeDevice[64];
    u32 CmdProbeDevice[4];
};
extern struct __wf_shim_0 __wf_base_0;

extern BOOL Initialized;
int PADReset(u32 mask);
void PADSetSpec(u32 spec);
extern u32 RecalibrateBits;
extern OSResetFunctionInfo ResetFunctionInfo;
extern u32 __PADSpec;
extern const char *__PADVersion;

BOOL fn_80142788() {
    struct __wf_shim_0* __wf_p0 = &__wf_base_0;
    s32 chan;
    if (Initialized) {
        return 1;
    }
    
    OSRegisterVersion(__PADVersion);

    if (__PADSpec)
        PADSetSpec(__PADSpec);

    Initialized = TRUE;

    if (__PADFixBits != 0) {
        OSTime time = OSGetTime();
        __OSWirelessPadFixMode
            = (u16)((((time)&0xffff) + ((time >> 16) & 0xffff) + ((time >> 32) & 0xffff) + ((time >> 48) & 0xffff))
                    & 0x3fffu);
    
        RecalibrateBits = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT;
    }

    for (chan = 0; chan < SI_MAX_CHAN; ++chan) {
        __wf_p0->CmdProbeDevice[chan] = (0x4D << 24) | (chan << 22) | ((__OSWirelessPadFixMode & 0x3fffu) << 8);
    }

    SIRefreshSamplingRate();
    OSRegisterResetFunction(&ResetFunctionInfo);

    return PADReset(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
}
