/* AXVPB.c: shipped SDK source, reproduced as the retail object fn_80148BCC.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/ax.h>
#include <dolphin/os.h>
#include "__ax.h"

#define AXSetVoiceSrcRatio fn_80148BCC
#include <dolphin.h>
#include <dolphin/ax.h>
#include "fake_tgmath.h"
#include "__ax.h"

void AXSetVoiceSrcRatio(AXVPB* p, float ratio) {
    u32 r;
    BOOL old;

    old = OSDisableInterrupts();
    r = 65536.0f* ratio;
    if (r > 0x40000) {
        r = 0x40000;
    }
    p->pb.src.ratioHi = ((u32)r >> 0x10);
    p->pb.src.ratioLo = ((u32)r);
    p->sync |= AX_SYNC_FLAG_COPYRATIO;
    OSRestoreInterrupts(old);
}
