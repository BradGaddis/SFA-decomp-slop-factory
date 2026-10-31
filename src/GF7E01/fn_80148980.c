#define AXSetVoiceAddr fn_80148980
#include <dolphin.h>
#include <dolphin/ax.h>

#include "__ax.h"

void AXSetVoiceAddr(AXVPB* p, AXPBADDR* addr) {
    BOOL old;
    u32* dst;
    u32* src;

    dst = (void*)&p->pb.addr;
    src = (void*)addr;

    old = OSDisableInterrupts();
    {
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src);
    }

    switch(addr->format) {
    case 0:
        ASSERTMSGLINE(1335, (addr->loopAddressLo & 0xF) > 1, "*** loop address on ADPCM frame header! ***\n");
        ASSERTMSGLINE(1340, (addr->endAddressLo & 0xF) > 1, "*** end address on ADPCM frame header! ***\n");
        ASSERTMSGLINE(1345, (addr->currentAddressLo & 0xF) > 1, "*** current address on ADPCM frame header! ***\n");
        break;
    case 10:
        dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0x08000000; dst+=1;
        *(dst) = 0; dst+=1;
        break;
    case 25:
        dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0; dst+=1;
        *(dst) = 0x01000000; dst+=1;
        *(dst) = 0; dst+=1;
        break;
    default:
        ASSERTMSGLINE(1389, 0, "unknown addr->formaqt in PB\n");
        break;
    }

    p->sync &= ~(AX_SYNC_FLAG_COPYLOOP | AX_SYNC_FLAG_COPYLOOPADDR | AX_SYNC_FLAG_COPYENDADDR | AX_SYNC_FLAG_COPYCURADDR);
    p->sync |= (AX_SYNC_FLAG_COPYADDR | AX_SYNC_FLAG_COPYADPCM);
    OSRestoreInterrupts(old);
}