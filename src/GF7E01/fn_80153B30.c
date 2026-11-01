/* CARDOpen.c: shipped SDK source, reproduced as the retail object fn_80153B30.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __CARDDiskNone lbl_802F9A40
#define __CARDPermMask lbl_8038589A
#include <dolphin/card.h>
#include "__card.h"

#define __CARDIsWritable fn_80153B30
static s32 __CARDAccess(CARDControl* card, CARDDir* ent);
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

s32 __CARDIsWritable(CARDControl* card, CARDDir* ent) {
    const DVDDiskID* diskID = card->diskID;
    s32 result;
    u8 perm;

    result = __CARDAccess(card, ent);
    if (result == CARD_RESULT_NOPERM) {
        perm = ent->permission & __CARDPermMask;
        if (perm & 0x20 && (memcmp(ent->gameName, __CARDDiskNone.gameName, sizeof(ent->gameName)) == 0 &&
                            memcmp(ent->company, __CARDDiskNone.company, sizeof(ent->company)) == 0))
        {
            return CARD_RESULT_READY;
        } else if (perm & 0x40 && (memcmp(ent->gameName, __CARDDiskNone.gameName, sizeof(ent->gameName)) == 0 &&
                                  memcmp(ent->company, diskID->company, sizeof(ent->company)) == 0))
        {
            return CARD_RESULT_READY;
        }
    }

    return result;
}
