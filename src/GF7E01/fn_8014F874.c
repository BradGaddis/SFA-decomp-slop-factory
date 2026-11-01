/* CARDBios.c: shipped SDK source, reproduced as the retail object fn_8014F874.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define CARDInit fn_8014F874
#define __CARDEncode lbl_80386888
#define __CARDVersion lbl_80385888
#define ResetFunctionInfo lbl_80269DF8

#include <dolphin/card.h>
#include "__card.h"

extern BOOL OnReset(BOOL final);
extern void __CARDSetDiskID(const DVDDiskID* id);
const char* __CARDVersion = "<< Dolphin SDK - CARD\tdebug build: Apr  5 2004 03:56:53 (0x2301) >>";
u32 __CARDFreq = EXI_FREQ_16M;
CARDControl __CARDBlock[2];
static u16 __CARDEncode;
static u16 __CARDFastMode;
DVDDiskID __CARDDiskNone;
static OSResetFunctionInfo ResetFunctionInfo = {OnReset, 127};

void CARDInit(void) {
    int chan;

    if (__CARDBlock[0].diskID && __CARDBlock[1].diskID) {
        return;
    }

    __CARDEncode = OSGetFontEncode();

    OSRegisterVersion(__CARDVersion);

    DSPInit();
    OSInitAlarm();

    for (chan = 0; chan < 2; ++chan) {
        CARDControl* card = &__CARDBlock[chan];

        card->result = CARD_RESULT_NOCARD;
        OSInitThreadQueue(&card->threadQueue);
        OSCreateAlarm(&card->alarm);
    }
    __CARDSetDiskID((void*)OSPhysicalToCached(0));

    OSRegisterResetFunction(&ResetFunctionInfo);
}
