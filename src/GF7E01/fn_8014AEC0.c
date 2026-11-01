/* chorus.c: shipped SDK source, reproduced as the retail object fn_8014AEC0.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define AXFXChorusInit fn_8014AEC0

#include <dolphin.h>
#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include "__axfx.h"


int AXFXChorusInit(AXFX_CHORUS* c) {
    s32* left;
    s32* right;
    s32* sur;
    u32 i;
    BOOL old;

	ASSERTMSGLINE(1074, c->baseDelay >= 5 && c->baseDelay <= 15 && c->variation >= 0 && c->variation <= 5 && c->period >= 500 && c->period <= 10000, "The value of specified parameter is out of range.");

	if (c->baseDelay < 5 || c->baseDelay > 15 || c->variation < 0 || c->variation > 5 || c->period < 500 || c->period > 10000) {
		return 0;
	}

    old = OSDisableInterrupts();
	c->work.lastLeft[0] = __AXFXAlloc(0x1680);
	ASSERTMSGLINE(0x442, c->work.lastLeft[0], "Can't allocate the memory.");

    if (c->work.lastLeft[0] != NULL) {
        c->work.lastRight[0] = (void*)(c->work.lastLeft[0] + 0x1E0);
        c->work.lastSur[0] = (void*)(c->work.lastRight[0] + 0x1E0);

        for (i = 1; i < 3; i++) {
            c->work.lastLeft[i] = (void*)&c->work.lastLeft[0][i * 0xA0];
            c->work.lastRight[i] = (void*)&c->work.lastRight[0][i * 0xA0];
            c->work.lastSur[i] = (void*)&c->work.lastSur[0][i * 0xA0];
        }

        left = c->work.lastLeft[0];
        right = c->work.lastRight[0];
        sur = c->work.lastSur[0];

        for (i = 0; i < 0x140; i++) {
            *left++ = 0;
            *right++ = 0;
            *sur++ = 0;
        }

        c->work.currentLast = 1;
        c->work.oldLeft[0] = c->work.oldLeft[1] = c->work.oldLeft[2] = c->work.oldLeft[3] = 0;
        c->work.oldRight[0] = c->work.oldRight[1] = c->work.oldRight[2] = c->work.oldRight[3] = 0;
        c->work.oldSur[0] = c->work.oldSur[1] = c->work.oldSur[2] = c->work.oldSur[3] = 0;
        c->work.src.trigger = 0x1E0;
        c->work.src.target = 0;
        OSRestoreInterrupts(old);
        return AXFXChorusSettings(c);
    }

    OSRestoreInterrupts(old);
    return 0;
}
