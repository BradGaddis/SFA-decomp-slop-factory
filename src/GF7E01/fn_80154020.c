/* CARDCreate.c: shipped SDK source, reproduced as the retail object fn_80154020.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/card.h>
#include "__card.h"

#define CreateCallbackFat fn_80154020
#include <dolphin/card.h>
#include "__card.h"

void CreateCallbackFat(s32 chan, s32 result) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    CARDCallback callback;

    card = &__CARDBlock[chan];
    callback = card->apiCallback;
    card->apiCallback = NULL;

    if (result >= 0) {
        dir = __CARDGetDirBlock(card);
        ent = &dir[card->freeNo];
        memcpy(ent->gameName, card->diskID->gameName, sizeof(ent->gameName));
        memcpy(ent->company,  card->diskID->company, sizeof(ent->company));
        ent->permission = 4;
        ent->copyTimes = 0;

        ASSERTLINE(111, CARDIsValidBlockNo(card, card->startBlock));
        ent->startBlock = (u16)card->startBlock;
        ent->bannerFormat = 0;
        ent->iconAddr = -1;
        ent->iconFormat = 0;
        ent->iconSpeed = 0;
        ent->commentAddr = -1;

        CARDSetIconSpeed(ent, 0, CARD_STAT_SPEED_FAST);
        card->fileInfo->offset = 0;
        card->fileInfo->iBlock = ent->startBlock;
        ent->time = OSTicksToSeconds(OSGetTime());
        result = __CARDUpdateDir(chan, callback);
        if (result < 0) {
            goto after;
        }
    } else {
after:;
        __CARDPutControlBlock(card, result);
        if (callback) {
            callback(chan, result);
        }
    }
}
