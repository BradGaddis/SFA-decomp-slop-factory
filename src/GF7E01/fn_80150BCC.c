/* CARDUnlock.c: shipped SDK source, reproduced as the retail object fn_80150BCC.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define InitCallback fn_80150BCC

#include <stdlib.h>
#include <dolphin.h>
#include <dolphin/card.h>
#include "__card.h"


void InitCallback(void* _task) {
    s32 chan;
    CARDControl* card;
    DSPTaskInfo* task;
    CARDDecParam* param;

    task = _task;
    for (chan = 0; chan < 2; ++chan) {
        card = &__CARDBlock[chan];
        if ((DSPTaskInfo*)&card->task == task)
            break;
    }

    ASSERTLINE(514, 0 <= chan && chan < 2);
    
    param = (CARDDecParam*)card->workArea;

    DSPSendMailToDSP(0xff000000);
    while (DSPCheckMailToDSP())
        ;

    DSPSendMailToDSP((u32)param);
    while (DSPCheckMailToDSP())
        ;
}
