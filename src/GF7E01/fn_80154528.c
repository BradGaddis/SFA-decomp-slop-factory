/* CARDProgram.c: shipped SDK source, reproduced as the retail object fn_80154528.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/card.h>
#include "__card.h"

#define ProgramCallback fn_80154528
#include <dolphin/card.h>
#include "__card.h"
#define TRUNC(n, a) (((u32)(n)) & ~((a)-1))
#define CARD_PROGRAM_SIZE 128

void ProgramCallback(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;
    u16* fat;
    CARDFileInfo* fileInfo;
    s32 length;

    card = &__CARDBlock[chan];

    if (result >= 0) {
        fileInfo = card->fileInfo;
        if (fileInfo->length < 0) {
            result = CARD_RESULT_CANCELED;
            goto error;
        }

        length = TRUNC(fileInfo->offset + card->sectorSize, card->sectorSize) - fileInfo->offset;
        fileInfo->length -= length;
        if (fileInfo->length > 0) {
            fat = __CARDGetFatBlock(card);
            fileInfo->offset += length;
            fileInfo->iBlock = fat[fileInfo->iBlock];

            if (fileInfo->iBlock < 5 || fileInfo->iBlock >= card->cBlock) {
                result = CARD_RESULT_BROKEN;
                goto error;
            }

            ASSERTLINE(94, OFFSET(fileInfo->length, CARD_PROGRAM_SIZE) == 0);
            ASSERTLINE(95, OFFSET(fileInfo->offset, card->sectorSize) == 0);

            result = __CARDWrite(chan, card->sectorSize * fileInfo->iBlock, fileInfo->length < card->sectorSize ? fileInfo->length : card->sectorSize, card->buffer, ProgramCallback);
            if (result >= 0) {
                return;
            }
        }
    }

error:
    callback = card->apiCallback;
    card->apiCallback = NULL;
    __CARDPutControlBlock(card, result);
    ASSERTLINE(114, callback);
    callback(chan, result);
}
