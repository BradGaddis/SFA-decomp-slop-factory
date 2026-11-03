#include <dolphin/card.h>
#include "__card.h"


s32 fn_8014EDD0(s32 chan) {
    BOOL err;
    u32 cmd;

    ASSERTLINE(492, 0 <= chan && chan < 2);

    if (!EXISelect(chan, 0, CARDFreq)) {
        return CARD_RESULT_NOCARD;
    }

    cmd = 0x89000000;
    err = FALSE;
    err |= !EXIImm(chan, &cmd, 1, EXI_WRITE, 0);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);

    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}
