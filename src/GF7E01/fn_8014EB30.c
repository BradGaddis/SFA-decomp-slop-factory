/* CARDBios.c: shipped SDK source, reproduced as the retail object fn_8014EB30.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __CARDEnableInterrupt fn_8014EB30

#include <dolphin/card.h>
#include "__card.h"


s32 __CARDEnableInterrupt(s32 chan, BOOL enable) {
    BOOL err;
    u32 cmd;

    ASSERTLINE(431, 0 <= chan && chan < 2);

    if (!EXISelect(chan, 0, CARDFreq)) {
        return CARD_RESULT_NOCARD;
    }

    cmd = enable ? 0x81010000 : 0x81000000;
    err = FALSE;
    err |= !EXIImm(chan, &cmd, 2, EXI_WRITE, NULL);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}
