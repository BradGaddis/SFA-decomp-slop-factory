#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"


#define ROUND(n, a) (((u32)(n) + (a)-1) & ~((a)-1))

struct __wf_shim_0 {
    u8 _pad_Si[68];
    SIControl Si;
};
extern struct __wf_shim_0 __wf_base_0;

 int fn_80139D9C(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes, SICallback callback) {
    struct __wf_shim_0* __wf_p0 = &__wf_base_0;
    BOOL enabled;
    u32 rLen;
    u32 i;
    u32 sr;
    union {
        u32 val;
        struct {
            u32 tcint : 1;
            u32 tcintmsk : 1;
            u32 comerr : 1;
            u32 rdstint : 1;
            u32 rdstintmsk : 1;
            u32 pad2 : 4;
            u32 outlngth : 7;
            u32 pad1 : 1;
            u32 inlngth : 7;
            u32 pad0 : 5;
            u32 channel : 2;
            u32 tstart : 1;
        } f;
    } comcsr;

    ASSERTMSGLINE(627, (chan >= 0) && (chan < 4), "SITransfer(): invalid channel.");
    ASSERTMSGLINE(629, (outputBytes != 0) && (outputBytes <= 128), "SITransfer(): output size is out of range (must be 1 to 128).");
    ASSERTMSGLINE(631, (inputBytes != 0) && (inputBytes <= 128), "SITransfer(): input size is out of range (must be 1 to 128).");

    enabled = OSDisableInterrupts();
    if (__wf_p0->Si.chan != -1) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    ASSERTLINE(641, (__SIRegs[SI_COMCSR_IDX] & (SI_COMCSR_TSTART_MASK | SI_COMCSR_TCINT_MASK)) == 0);
    sr = __SIRegs[SI_STATUS_IDX];
    sr &= (0x0F000000 >> (chan* 8));
    __SIRegs[SI_STATUS_IDX] = sr;
    
    __wf_p0->Si.chan = chan;
    __wf_p0->Si.callback = callback;
    __wf_p0->Si.inputBytes = inputBytes;
    __wf_p0->Si.input = input;

    rLen = ROUND(outputBytes, 4) / 4;
    for (i = 0; i < rLen; i++) {
        __SIRegs[i + 0x20] = ((u32*)output)[i];
    }
    
    comcsr.val = __SIRegs[SI_COMCSR_IDX];
    comcsr.f.tcint = 1;
    comcsr.f.tcintmsk = callback ? 1 : 0;
    comcsr.f.outlngth = outputBytes == 0x80 ? 0 : outputBytes;
    comcsr.f.inlngth = inputBytes == 0x80 ? 0 : inputBytes;
    comcsr.f.channel = chan;
    comcsr.f.tstart = 1;

    __SIRegs[SI_COMCSR_IDX] = comcsr.val;
    OSRestoreInterrupts(enabled);
    return 1;
}
