#include <dolphin/card.h>
#include "__card.h"


int fn_8014ECE0(s32 chan, u16* id) {
    BOOL err;
    u32 cmd;

    ASSERTLINE(471, 0 <= chan && chan < 2);

    if (!EXISelect(chan, 0, CARDFreq)) {
        return CARD_RESULT_NOCARD;
    }
    cmd = 0x85000000;
    err = 0;
    err |= !EXIImm(chan, &cmd, 2, EXI_WRITE, 0);
    err |= !EXISync(chan);
    err |= !EXIImm(chan, id, 2, EXI_READ, 0);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}
