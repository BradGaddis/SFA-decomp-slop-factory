/* chorus.c: shipped SDK source, reproduced as the retail object fn_8014B158.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define OSDisableInterrupts OSDisableInterrupts
#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include <dolphin/os.h>

#define AXFXChorusSettings fn_8014B158
#include <dolphin.h>
#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include "__axfx.h"

int AXFXChorusSettings(AXFX_CHORUS* c) {
    BOOL old;

	ASSERTMSGLINE(1159, c->baseDelay >= 5 && c->baseDelay <= 15 && c->variation >= 0 && c->variation <= 5 && c->period >= 500 && c->period <= 10000, "The value of specified parameter is out of range.");
	if (c->baseDelay < 5 || c->baseDelay > 15 || c->variation < 0 || c->variation > 5 || c->period < 500 || c->period > 10000) {
		return 0;
	}

    old = OSDisableInterrupts();
    c->work.currentPosHi = 0x140 - ((c->baseDelay - 5) << 5);
    c->work.currentPosLo = 0;
    c->work.currentPosHi = (c->work.currentPosHi + ((c->work.currentLast - 1) * 0xA0/1)) % 480;
    c->work.pitchOffsetPeriod = ((c->period / 5) + 1) & ~(1);
    c->work.pitchOffsetPeriodCount = c->work.pitchOffsetPeriod >> 1;
    c->work.pitchOffset = (c->variation << 0x10) / (c->work.pitchOffsetPeriod * 5);
    OSRestoreInterrupts(old);
    return 1;
}
