/* CARDMount.c: shipped SDK source, reproduced as the retail object fn_801531A4.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __CARDBlock lbl_802F9820
#define EXISetExiCallback fn_80137BD0
#define EXIDetach fn_80138000
#define OSCancelAlarm fn_8012E338
#include <dolphin/card.h>
#include "__card.h"

#define CARDUnmount fn_801531A4
static void DoUnmount(s32 chan, s32 result);
#include <dolphin/card.h>
#include <dolphin/exi.h>
#include "os/__os.h"
#include "__card.h"
static inline void DoUnmount(s32 chan, s32 result) {
    CARDControl* card;
    BOOL enabled;

    ASSERTLINE(758, 0 <= chan && chan < 2);

    card = &__CARDBlock[chan];
    enabled = OSDisableInterrupts();
    if (card->attached) {
        EXISetExiCallback(chan, 0);
        EXIDetach(chan);
        OSCancelAlarm(&card->alarm);
        card->attached = FALSE;
        card->result = result;
        card->mountStep = 0;
    }
    OSRestoreInterrupts(enabled);
}

s32 CARDUnmount(s32 chan) {
    CARDControl* card;
    s32 result;

    ASSERTLINE(793, 0 <= chan && chan < 2);

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0)
        return result;

    DoUnmount(chan, CARD_RESULT_NOCARD);
    return CARD_RESULT_READY;
}
