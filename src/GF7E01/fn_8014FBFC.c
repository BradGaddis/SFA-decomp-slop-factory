/* CARDBios.c: shipped SDK source, reproduced as the retail object fn_8014FBFC.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __CARDBlock lbl_802F9820
#define OSSleepThread fn_80136C44
#include <dolphin/card.h>
#include "__card.h"

#define __CARDSync fn_8014FBFC
static s32 CARDGetResultCode(s32 chan);
#include <dolphin/card.h>
#include "__card.h"
static inline s32 CARDGetResultCode(s32 chan) {
    CARDControl* card;
    
    ASSERTLINE(1292, 0 <= chan && chan < 2);

    if (chan < 0 || chan >= 2) {
        return CARD_RESULT_FATAL_ERROR;
    }
    card = &__CARDBlock[chan];
    return card->result;
}

s32 __CARDSync(s32 chan) {
    CARDControl* block;
    s32 result;
    s32 enabled;

    block = &__CARDBlock[chan];
    enabled = OSDisableInterrupts();
    while ((result = CARDGetResultCode(chan)) == CARD_RESULT_BUSY) {
        OSSleepThread(&block->threadQueue);
    }

    OSRestoreInterrupts(enabled);
    return result;
}
