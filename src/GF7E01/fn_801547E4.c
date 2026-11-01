/* CARDErase.c: shipped SDK source, reproduced as the retail object fn_801547E4.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/card.h>
#include "__card.h"

#define EraseCallback fn_801547E4
#define EraseCallbackNext fn_80154954
extern void fn_80154954(s32 chan, s32 result);
#define __CARDBlock lbl_802F9820
extern CARDControl lbl_802F9820[2];
#define __CARDGetDirBlock fn_801515F4
#define __CARDUpdateDir fn_80151794
#define __CARDGetFatBlock fn_801511F0
#define __CARDEraseSector fn_8014F764
extern CARDDir* fn_801515F4(CARDControl* card);
extern s32 fn_80151794(s32 chan, CARDCallback callback);
extern void* fn_801511F0(CARDControl* card);
extern s32 fn_8014F764(s32 chan, u32 addr, CARDCallback callback);


void EraseCallback(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;
    u16* fat;
    CARDDir* dir;
    CARDDir* ent;
    CARDFileInfo* fileInfo;

    card = &__CARDBlock[chan];

    if (result >= 0) {
        fileInfo = card->fileInfo;
        if (fileInfo->length < 0) {
            result = CARD_RESULT_CANCELED;
            goto error;
        }

        fileInfo->length -= card->sectorSize;
        if (fileInfo->length <= 0) {
            dir = __CARDGetDirBlock(card);
            ent = dir + fileInfo->fileNo;
            ent->time = OSTicksToSeconds(OSGetTime());
            callback = card->apiCallback;
            card->apiCallback = NULL;

            result = __CARDUpdateDir(chan, callback);
        } else {
            fat = __CARDGetFatBlock(card);
            fileInfo->offset += card->sectorSize;
            fileInfo->iBlock = fat[fileInfo->iBlock];

            if (fileInfo->iBlock < 5 || fileInfo->iBlock >= card->cBlock) {
                result = CARD_RESULT_BROKEN;
                goto error;
            }

            result = __CARDEraseSector(chan, card->sectorSize * fileInfo->iBlock, EraseCallbackNext);
        }        
        
        if (result < 0) {
            goto error;
        }
        return;
    }

error:
    callback = card->apiCallback;
    card->apiCallback = NULL;
    __CARDPutControlBlock(card, result);
    ASSERTLINE(98, callback);
    callback(chan, result);
}
