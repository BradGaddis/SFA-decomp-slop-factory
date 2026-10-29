#include <dolphin/types.h>
#include <dolphin/exi.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>

#define REG_MAX 5

#define STATE_IDLE 0
#define STATE_DMA 1
#define STATE_IMM 2
#define STATE_BUSY 3
#define STATE_SELECTED 4
#define STATE_ATTACHED 8
#define STATE_LOCKED 16

#define MAX_IMM 4

extern EXIControl Ecb_802DE2F0[3];

u32 fn_8012DFD8(void); /* __OSGetDIConfig */
u32 fn_8012D674(void); /* OSGetConsoleType */

static inline void CompleteTransfer(s32 chan) {
    EXIControl* exi;
    u8* buf;
    u32 data;
    int i;
    int len;

    exi = &Ecb_802DE2F0[chan];
    ASSERTLINE(366, 0 <= chan && chan < 3);

    if (exi->state & STATE_BUSY) {
        if (exi->state & STATE_IMM) {
            if ((len = exi->immLen) != 0) {
                buf = exi->immBuf;
                data = __EXIRegs[(chan * 5) + 4];
                for (i = 0; i < len; i++) {
                    *buf++ = data >> ((3 - i) * 8);
                }
            }
        }
        exi->state &= ~STATE_BUSY;
    }
}

BOOL EXISync(s32 chan) {
    EXIControl* exi;
    int rc;
    BOOL enabled;

    exi = &Ecb_802DE2F0[chan];
    rc = 0;
    ASSERTLINE(565, 0 <= chan && chan < 3);

    while ((exi->state & STATE_SELECTED)) {
        if (!(__EXIRegs[(chan * 5) + 3] & 1)) {
            enabled = OSDisableInterrupts();
            if (exi->state & STATE_SELECTED) {
                CompleteTransfer(chan);
                if (fn_8012DFD8() != 0xFF || (fn_8012D674() & 0xf0000000) == 0x20000000
                    || exi->immLen != 4 || (__EXIRegs[chan * 5] & 0x70)
                    || (__EXIRegs[(chan * 5) + 4] != 0x01010000
                        && __EXIRegs[(chan * 5) + 4] != 0x05070000
                        && __EXIRegs[(chan * 5) + 4] != 0x04220001)
                    || __OSDeviceCode == 0x8200) {
                    rc = 1;
                }
            }
            OSRestoreInterrupts(enabled);
            break;
        }
    }

    ASSERTLINE(593, !(exi->state & STATE_BUSY));
    return rc;
}
