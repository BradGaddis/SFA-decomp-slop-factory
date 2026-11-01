/* reverb_std.c: shipped SDK source, reproduced as the retail object fn_8014AA98.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define ReverbSTDModify fn_8014A320
#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include <dolphin/os.h>

#define AXFXReverbStdSettings fn_8014AA98

int AXFXReverbStdSettings(AXFX_REVERBSTD* rev) {
	int ret;
    BOOL old;

    old = OSDisableInterrupts();
    rev->tempDisableFX = 1;
    ret = ReverbSTDModify(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay);
    rev->tempDisableFX = 0;
    OSRestoreInterrupts(old);
    return ret;
}
