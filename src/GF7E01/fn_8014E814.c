/* CARDBios.c: shipped SDK source, reproduced as the retail object fn_8014E814.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __CARDBlock lbl_802F9820
#define EXISetExiCallback fn_80137BD0
#define OSCancelAlarm fn_8012E338
#include <dolphin/card.h>
#include "__card.h"

#define __CARDExtHandler fn_8014E814
#include <dolphin/card.h>
#include "__card.h"

void __CARDExtHandler(s32 chan, OSContext* context) {
    CARDControl* card;
    CARDCallback callback;

    ASSERTLINE(232, 0 <= chan && chan < 2);

    card = &__CARDBlock[chan];
    if (card->attached) {
        ASSERTLINE(239, card->txCallback == 0);
        card->attached = FALSE;
        EXISetExiCallback(chan, 0);
        OSCancelAlarm(&card->alarm);
        callback = card->exiCallback;

        if (callback) {
            card->exiCallback = 0;
            callback(chan, CARD_RESULT_NOCARD);
        }

        if (card->result != CARD_RESULT_BUSY) {
            card->result = CARD_RESULT_NOCARD;
        }

        callback = card->extCallback;
        if (callback && CARD_MAX_MOUNT_STEP <= card->mountStep) {
            card->extCallback = 0;
            callback(chan, CARD_RESULT_NOCARD);
        }
    }
}
