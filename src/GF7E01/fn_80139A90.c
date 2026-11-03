#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"


struct __wf_shim_0 {
    u8 _pad_InputBufferVcount[480];
    volatile u32 InputBufferVcount[4];
};
extern struct __wf_shim_0 __wf_base_0;

BOOL fn_80139A90(BOOL enable) {
    struct __wf_shim_0* __wf_p0 = &__wf_base_0;
    BOOL enabled;
    BOOL rc;
    u32 reg;
    int i;

    enabled = OSDisableInterrupts();
    reg = __SIRegs[SI_COMCSR_IDX];
    rc = ((reg & SI_COMCSR_RDSTINTMSK_MASK) != 0) ? TRUE : FALSE;

    if (enable) {
        reg |= SI_COMCSR_RDSTINTMSK_MASK;
        
        for (i = 0; i < 4; i++) {
            __wf_p0->InputBufferVcount[i] = 0;
        }
    } else {
        reg &= ~SI_COMCSR_RDSTINTMSK_MASK;
    }

    reg &= ~(SI_COMCSR_TCINT_MASK | SI_COMCSR_TSTART_MASK);
    __SIRegs[SI_COMCSR_IDX] = reg;

    OSRestoreInterrupts(enabled);
    return rc;
}
