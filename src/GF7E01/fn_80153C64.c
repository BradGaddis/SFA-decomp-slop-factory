/* CARDOpen.c: shipped SDK source, reproduced as the retail object fn_80153C64.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __CARDPermMask lbl_8038589A
#define __CARDDiskNone lbl_802F9A40
#include <dolphin/card.h>
#include "__card.h"

#define __CARDIsReadable fn_80153C64
s32 __CARDAccess(CARDControl* card, CARDDir* ent);
static s32 __CARDIsWritable(CARDControl* card, CARDDir* ent);
#include <dolphin/card.h>
#include "__card.h"
static inline s32 __CARDIsWritable(CARDControl* card, CARDDir* ent) {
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

s32 __CARDIsReadable(CARDControl* card, CARDDir* ent) {
    s32 result = __CARDIsWritable(card, ent);
    if (result == CARD_RESULT_NOPERM && (ent->permission & 0x4)) {
        return CARD_RESULT_READY;
    }

    return result;
}
