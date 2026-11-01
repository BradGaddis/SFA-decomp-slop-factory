/* reverb_std.c: shipped SDK source, reproduced as the retail object fn_8014A9E0.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define ReverbSTDCreate fn_80149EA4
#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include <dolphin/os.h>

#define AXFXReverbStdInit fn_8014A9E0

int AXFXReverbStdInit(AXFX_REVERBSTD* rev) {
    int ret;
    BOOL old;

    old = OSDisableInterrupts();
    rev->tempDisableFX = 0;
    ret = ReverbSTDCreate(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay);
    OSRestoreInterrupts(old);
    return ret;
}
