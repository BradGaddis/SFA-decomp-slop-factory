/* CARDBlock.c: shipped SDK source, reproduced as the retail object fn_801512CC.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/card.h>
#include "__card.h"

#define EraseCallback fn_801512CC
void WriteCallback(s32 chan, s32 result);
static void* __CARDGetFatBlock(CARDControl* card);
#include <dolphin/card.h>
#include "__card.h"
static inline void* __CARDGetFatBlock(CARDControl* card) {
    ASSERTLINE(57, card->currentFat);
    return card->currentFat;
}

void EraseCallback(s32 chan, s32 result) {
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback;
    u16* fat;
    u32 addr;

    if (result < 0)
        goto error;

    fat = __CARDGetFatBlock(card);
    addr = ((u32)fat - (u32)card->workArea) / CARD_SYSTEM_BLOCK_SIZE * card->sectorSize;
    result = __CARDWrite(chan, addr, CARD_SYSTEM_BLOCK_SIZE, fat, WriteCallback);
    if (result < 0)
        goto error;

    return;

error:
    if (!card->apiCallback)
        __CARDPutControlBlock(card, result);

    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = NULL;
        callback(chan, result);
    }
}
