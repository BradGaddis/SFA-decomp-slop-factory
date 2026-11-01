/* CARDBios.c: shipped SDK source, reproduced as the retail object fn_8014EE7C.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/card.h>
#include "__card.h"

#define TimeoutHandler fn_8014EE7C
#include <dolphin/card.h>
#include "__card.h"

void TimeoutHandler(OSAlarm* alarm, OSContext* context) {
    s32 chan;
    CARDControl* card;
    CARDCallback callback;
    for (chan = 0; chan < 2; ++chan) {
        card = &__CARDBlock[chan];
        if (alarm == &card->alarm) {
            break;
        }
    }

    ASSERTLINE(578, 0 <= chan && chan < 2);

    if (!card->attached) {
        return;
    }

    EXISetExiCallback(chan, NULL);
    callback = card->exiCallback;
    if (callback) {
        card->exiCallback = 0;
        callback(chan, CARD_RESULT_IOERROR);
    }
}
