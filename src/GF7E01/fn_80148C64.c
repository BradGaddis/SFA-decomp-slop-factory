/* AXVPB.c: shipped SDK source, reproduced as the retail object fn_80148C64.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/ax.h>
#include <dolphin/os.h>
#include "__ax.h"

#define AXSetVoiceAdpcmLoop fn_80148C64

void AXSetVoiceAdpcmLoop(AXVPB* p, AXPBADPCMLOOP* adpcmloop) {
    BOOL old;
    u16* dst;
    u16* src;

    dst = (void*)&p->pb.adpcmLoop;
    src = (void*)adpcmloop;
    old = OSDisableInterrupts();
    {
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
    }
    p->sync |= AX_SYNC_FLAG_COPYADPCMLOOP;
    OSRestoreInterrupts(old);
}
