#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"


struct __wf_shim_0 {
    u8 _pad_InputBufferValid[432];
    BOOL InputBufferValid[4];
    u32 InputBuffer[4][2];
};
extern struct __wf_shim_0 __wf_base_0;

u32 SIGetStatus(s32 chan);

static inline BOOL SIGetResponseRaw(struct __wf_shim_0* __wf_p0, s32 chan);

static inline BOOL SIGetResponseRaw(struct __wf_shim_0* __wf_p0, s32 chan) {
    u32 sr;

    sr = SIGetStatus(chan);
    if (sr & 0x20) {
        __wf_p0->InputBuffer[chan][0] = __SIRegs[1 + chan * 3];
        __wf_p0->InputBuffer[chan][1] = __SIRegs[2 + chan * 3];
        __wf_p0->InputBufferValid[chan] = TRUE;
        return TRUE;
    }

    return FALSE;
}

BOOL fn_8013A290(s32 chan, void* data) {
    struct __wf_shim_0* __wf_p0 = &__wf_base_0;
    BOOL rc;
    BOOL enabled;

    ASSERTMSGLINE(971, ((chan >= 0) && (chan < 4)), "fn_8013A290(): invalid channel.");
    enabled = OSDisableInterrupts();
    SIGetResponseRaw(__wf_p0, chan);
    rc = __wf_p0->InputBufferValid[chan];
    __wf_p0->InputBufferValid[chan] = FALSE;
    
    if (rc) {
        ((u32*)data)[0] = __wf_p0->InputBuffer[chan][0];
        ((u32*)data)[1] = __wf_p0->InputBuffer[chan][1];
    }

    OSRestoreInterrupts(enabled);
    return rc;
}
