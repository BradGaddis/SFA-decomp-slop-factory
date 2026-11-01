/* reverb_hi.c: shipped SDK source, reproduced as the retail object fn_80149C6C.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define ReverbHICreate fn_80148D18
#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include <dolphin/os.h>

#define AXFXReverbHiInit fn_80149C6C

int AXFXReverbHiInit(AXFX_REVERBHI* rev) {
    int ret;
    BOOL old;

    old = OSDisableInterrupts();
    rev->tempDisableFX = 0;
    ret = ReverbHICreate(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay, rev->crosstalk);
    OSRestoreInterrupts(old);
    return ret;
}
