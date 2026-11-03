#include <stdlib.h>
#include <dolphin.h>
#include <dolphin/card.h>
#include "__card.h"

 void fn_80150BCC(void* _task) {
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
