/* CARDOpen.c: shipped SDK source, reproduced as the retail object fn_80153D58.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __CARDGetDirBlock fn_801515F4
#define __CARDDiskNone lbl_802F9A40
#include <dolphin/card.h>
#include "__card.h"

#define __CARDGetFileNo fn_80153D58
static s32 __CARDAccess(CARDControl* card, CARDDir* ent);
static BOOL __CARDCompareFileName(CARDDir* ent, const char* fileName);
#include <dolphin/card.h>
#include "__card.h"
static inline s32 __CARDAccess(CARDControl* card, CARDDir* ent) {
    const DVDDiskID* diskID = card->diskID;

    if (ent->gameName[0] == 0xFF)
        return CARD_RESULT_NOFILE;

    if (diskID == &__CARDDiskNone
     || (memcmp(ent->gameName, diskID->gameName, sizeof(ent->gameName)) == 0
      && memcmp(ent->company, diskID->company, sizeof(ent->company)) == 0))
        return CARD_RESULT_READY;

    return CARD_RESULT_NOPERM;
}
static inline BOOL __CARDCompareFileName(CARDDir* ent, const char* fileName) {
    char* entName = (char*)ent->fileName;
    char c1;
    char c2;
    int n = CARD_FILENAME_MAX;

    while (--n >= 0) {
        if ((c1 = *entName++) != (c2 = *fileName++))
            return FALSE;
        else if (c2 == '\0')
            return TRUE;
    }

    if (*fileName == '\0')
        return TRUE;
    return FALSE;
}

s32 __CARDGetFileNo(CARDControl* card, const char* fileName, s32* pfileNo) {
    CARDDir* dir;
    CARDDir* ent;
    s32 fileNo;
    s32 result;

    if (!card->attached)
        return CARD_RESULT_NOCARD;

    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
        ent = &dir[fileNo];
        result = __CARDAccess(card, ent);

        if (result < 0)
            continue;
        if (__CARDCompareFileName(ent, fileName)) {
            *pfileNo = fileNo;
            return CARD_RESULT_READY;
        }
    }

    return CARD_RESULT_NOFILE;
}
