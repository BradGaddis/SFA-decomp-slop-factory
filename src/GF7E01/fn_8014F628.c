/* CARDBios.c: shipped SDK source, reproduced as the retail object fn_8014F628.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/card.h>
#include "__card.h"

#define __CARDWritePage fn_8014F628
void SetupTimeoutAlarm(CARDControl* card);
s32 __CARDStart(s32 chan, CARDCallback txCallback, CARDCallback exiCallback);
extern BOOL OnReset(BOOL f);
#include <dolphin/card.h>

#include "__card.h"

#if DEBUG
const char* __CARDVersion = "<< Dolphin SDK - CARD\tdebug build: Apr  5 2004 03:56:53 (0x2301) >>";
#else
const char* __CARDVersion = "<< Dolphin SDK - CARD\trelease build: Apr  5 2004 04:15:35 (0x2301) >>";
#endif

u32 __CARDFreq = EXI_FREQ_16M;

CARDControl __CARDBlock[2];

static u16 __CARDEncode;
static u16 __CARDFastMode;

DVDDiskID __CARDDiskNone;

// prototypes

static OSResetFunctionInfo ResetFunctionInfo = {OnReset, 127};
#define AD1(x) ((u8)(((x) >> 17) & 0x7f))
#define AD1EX(x) ((u8)(AD1(x) | 0x80));
#define AD2(x) ((u8)(((x) >> 9) & 0xff))
#define AD3(x) ((u8)(((x) >> 7) & 0x03))
#define BA(x) ((u8)((x)&0x7f))

s32 __CARDWritePage(s32 chan, CARDCallback callback) {
    CARDControl* card;
    s32 result;

    ASSERTLINE(903, 0 <= chan && chan < 2);

    card = &__CARDBlock[chan];
    ASSERTLINE(905, card->addr % card->pageSize == 0);
    ASSERTLINE(906, card->addr < (u32) card->size * 1024 * 1024 / 8);
    card->cmd[0] = 0xF2;

    if (card->pageSize > 0x80) {
        card->cmd[1] = AD1(card->addr) | 0x80;
    } else {
        card->cmd[1] = AD1(card->addr);
    }

    card->cmd[2] = AD2(card->addr);
    card->cmd[3] = AD3(card->addr);
    card->cmd[4] = BA(card->addr);
    card->cmdlen = 5;
    card->mode = 1;
    card->retry = 3;

    result = __CARDStart(chan, 0, callback);
    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        if (!EXIImmEx(chan, card->cmd, card->cmdlen, EXI_WRITE) ||
            !EXIDma(chan, card->buffer, card->pageSize, card->mode, __CARDTxHandler))
        {
            card->exiCallback = 0;
            EXIDeselect(chan);
            EXIUnlock(chan);
            result = CARD_RESULT_NOCARD;
        } else {
            result = CARD_RESULT_READY;
        }
    }
    
    return result;
}
