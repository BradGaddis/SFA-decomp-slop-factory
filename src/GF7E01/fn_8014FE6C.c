#include <stdlib.h>
#include <dolphin.h>
#include <dolphin/card.h>
#include "__card.h"

#undef SEC_AD1
#undef SEC_AD2
#undef SEC_AD3
#undef SEC_BA

#define SEC_AD1(x) ((u8)(((x) >> 29) & 0x03))
#define SEC_AD2(x) ((u8)(((x) >> 21) & 0xff))
#define SEC_AD3(x) ((u8)(((x) >> 19) & 0x03))
#define SEC_BA(x) ((u8)(((x) >> 12) & 0x7f))

s32 fn_8014FE6C(s32 chan, u32 data, void* rbuf, s32 rlen, int mode) {
    CARDControl* card;
    BOOL err;
    u8 cmd[5];

    ASSERTLINE(240, 0 <= chan && chan < 2);

    card = &__CARDBlock[chan];
    if (!EXISelect(chan, 0, CARDFreq))
        return CARD_RESULT_NOCARD;

    data &= 0xfffff000;
    memset(cmd, 0, 5);
    cmd[0] = 0x52;
    if (mode == 0) {
        cmd[1] = SEC_AD1(data);
        cmd[2] = SEC_AD2(data);
        cmd[3] = SEC_AD3(data);
        cmd[4] = SEC_BA(data);
    } else {
        cmd[1] = (u8)((data & 0xff000000) >> 24);
        cmd[2] = (u8)((data & 0x00ff0000) >> 16);
    }

    err = FALSE;
    err |= !EXIImmEx(chan, cmd, 5, 1);
    err |= !EXIImmEx(chan, (u8* )card->workArea + (u32)sizeof(CARDID), card->latency, 1);
    err |= !EXIImmEx(chan, rbuf, rlen, 0);
    err |= !EXIDeselect(chan);

    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}
