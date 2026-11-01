/* CARDBios.c: shipped SDK source, reproduced as the retail object fn_8014EA04.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __CARDBlock lbl_802F9820
#define EXIProbe fn_80137DC0
#include <dolphin/card.h>
#include "__card.h"

#define __CARDTxHandler fn_8014EA04
#include <dolphin/card.h>
#include "__card.h"

void __CARDTxHandler(s32 chan, OSContext* context) {
    CARDControl* card;
    CARDCallback callback;
    int err;

    ASSERTLINE(365, 0 <= chan && chan < 2);
    
    card = &__CARDBlock[chan];
    err = !EXIDeselect(chan);
    EXIUnlock(chan);
    callback = card->txCallback;
    if (callback) {
        card->txCallback = NULL;
        callback(chan, (!err && EXIProbe(chan)) ? CARD_RESULT_READY : CARD_RESULT_NOCARD);
    }
}
