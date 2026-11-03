#include <dolphin/exi.h>
#include <dolphin/os.h>
#include "__os.h"

extern u32 lbl_8038656C;
extern s32 lbl_80386560;
extern u32 lbl_80386564;
extern u32 lbl_80386568;
BOOL fn_80138E3C(s32 chan, u32 dev, u32* revision);
void __OSEnableBarnacle(s32 chan, u32 dev);

void __OSEnableBarnacle(s32 chan, u32 dev) {
    u32 id;

    if (!EXIGetID(chan, dev, &id)) {
        return;
    }

    switch (id) {
    case EXI_MEMORY_CARD_59:
    case EXI_MEMORY_CARD_123:
    case EXI_MEMORY_CARD_251:
    case EXI_MEMORY_CARD_507:
    case EXI_USB_ADAPTER:
    case EXI_NPDP_GDEV:
    case EXI_MODEM:
    case 0x03010000:
    case 0x04020100:
    case EXI_ETHER:
    case 0x04020300:
    case 0x04220000:
    case EXI_RS232C:
    case EXI_MIC:
    case EXI_AD16:
    case EXI_STREAM_HANGER:
    case 0x80000004:
    case 0x80000008:
    case 0x80000010:
    case 0x80000020:
    case 0xFFFFFFFF:
        break;
    default:
        if (fn_80138E3C(chan, dev, &id)) {
            lbl_80386560 = chan;
            lbl_80386564 = dev;
            lbl_80386568 = lbl_8038656C = 0xA5FF005A;
            break;
        }
    }
}
