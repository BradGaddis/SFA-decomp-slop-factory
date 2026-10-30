#include <dolphin.h>
#include <dolphin/ax.h>
#include <dolphin/axfx.h>

#include "__ax.h"

/* AXVPB setters and __AXGetCurrentProfile: the AX unit that retail split here.
   Symbol names are the retail split names from config/GF7E01/symbols.txt.
     fn_80148934 AXSetVoiceType
     fn_80148980 AXSetVoiceAddr
     fn_80148A90 AXSetVoiceAdpcm
     fn_80148B34 AXSetVoiceSrc
     fn_80148BCC AXSetVoiceSrcRatio
     fn_80148C64 AXSetVoiceAdpcmLoop
     fn_80148CD0 __AXGetCurrentProfile
   Every data object referenced lives in another retail unit, so this object
   owns .text only. */

extern u32 lbl_80386848;   /* AXPROFILE* __AXProfile          (.sbss) */
extern u32 lbl_8038684C;   /* u32 __AXMaxProfiles             (.sbss) */
extern u32 lbl_80386850;   /* u32 __AXCurrentProfile          (.sbss) */
extern u32 lbl_80386854;   /* u32 __AXProfileInitialized      (.sbss) */
extern u32 fn_801EFB1C(f32); /* __cvt_fp2unsigned */

void fn_80148934(AXVPB* p, u16 type) {
    BOOL old;

    old = OSDisableInterrupts();
    p->pb.type = type;
    p->sync |= AX_SYNC_FLAG_COPYTYPE;
    OSRestoreInterrupts(old);
}

void fn_80148980(AXVPB* p, AXPBADDR* addr) {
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

void fn_80148A90(AXVPB* p, AXPBADPCM* adpcm) {
    BOOL old;
    u32* dst;
    u32* src;

    dst = (void*)&p->pb.adpcm;
    src = (void*)adpcm;

    old = OSDisableInterrupts();

    {
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
    }
    p->sync |= AX_SYNC_FLAG_COPYADPCM;
    OSRestoreInterrupts(old);
}

void fn_80148B34(AXVPB* p, AXPBSRC* src_) {
    BOOL old;
    u16* dst;
    u16* src;

    dst = (void*)&p->pb.src;
    src = (void*)src_;

    old = OSDisableInterrupts();
    {
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
    }
    p->sync &= ~(AX_SYNC_FLAG_COPYRATIO);
    p->sync |= AX_SYNC_FLAG_COPYSRC;
    OSRestoreInterrupts(old);
}

void fn_80148BCC(AXVPB* p, float ratio) {
    u32 r;
    BOOL old;

    old = OSDisableInterrupts();
    r = 65536.0f * ratio;
    if (r > 0x40000) {
        r = 0x40000;
    }
    p->pb.src.ratioHi = ((u32)r >> 0x10);
    p->pb.src.ratioLo = ((u32)r);
    p->sync |= AX_SYNC_FLAG_COPYRATIO;
    OSRestoreInterrupts(old);
}

void fn_80148C64(AXVPB* p, AXPBADPCMLOOP* adpcmloop) {
    BOOL old;
    u16* dst;
    u16* src;

    dst = (void*)&p->pb.adpcmLoop;
    src = (void*)adpcmloop;
    old = OSDisableInterrupts();
    {
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
        *(dst) = *(src); dst+=1; src+=1;
    }
    p->sync |= AX_SYNC_FLAG_COPYADPCMLOOP;
    OSRestoreInterrupts(old);
}

#define PI 3.14159265358979323846f


#undef _DOLPHIN_AX_INTERNAL_H_
#include "__ax.h"

AXPROFILE* fn_80148CD0(void) {
    AXPROFILE* profile;

    if (lbl_80386854 != 0) {
        profile = &((AXPROFILE*)lbl_80386848)[lbl_80386850];
        lbl_80386850 += 1;
        lbl_80386850 %= lbl_8038684C;
        return profile;
    }

    return 0;
}


#undef _DOLPHIN_AX_INTERNAL_H_
