#include <dolphin.h>
#include <dolphin/mix.h>

#define MIX_SOUND_MODE_MONO 0
#define MIX_SOUND_MODE_STEREO 1
#define MIX_SOUND_MODE_SURROUND 2
#define MIX_SOUND_MODE_DPL2 3

typedef struct MIXData {
    u16 volume[965];
    int panTable[128];
    s16 dpl2Front[128];
    s16 dpl2Rear[128];
} MIXData;

extern MIXData lbl_80269030;
extern MIXChannel lbl_802F8020[64];
extern u32 lbl_80386860;

extern void fn_8014BB88(MIXChannel* channel);

static inline u16 __MIXGetVolume(MIXData* tbl, int db_) {
    int db = db_;
    if (db <= -0x388) {
        return 0;
    }
    if (db >= 0x3C) {
        return 0xFF64;
    }
    return tbl->volume[db + 0x388];
}

void fn_8014BD0C(AXVPB* axvpb, u32 mode, int input, int auxA, int auxB, int pan, int span, int fader) {
    BOOL old;
    MIXChannel* c;
    u16 mixerCtrl;
    u16* p;
    MIXData* tbl;

    tbl = &lbl_80269030;
    c = &lbl_802F8020[axvpb->index];

    c->axvpb = axvpb;
    c->mode = mode & 7;
    c->input = input;
    c->auxA = auxA;
    c->auxB = auxB;
    c->pan = pan;
    c->span = span;
    c->fader = fader;

    fn_8014BB88(c);

    if (c->mode & 4) {
        c->v = 0;
    } else {
        c->v = __MIXGetVolume(tbl, input);
    }

    mixerCtrl = 0;

    switch(lbl_80386860) {
    case MIX_SOUND_MODE_MONO:
        c->vL = __MIXGetVolume(tbl, c->fader + c->f);
        c->vR = __MIXGetVolume(tbl, c->fader + c->f);
        c->vS = __MIXGetVolume(tbl, c->fader + c->b - 30);

        if (c->mode & 1) {
            c->vAL = __MIXGetVolume(tbl, c->auxA + c->f);
            c->vAR = __MIXGetVolume(tbl, c->auxA + c->f);
            c->vAS = __MIXGetVolume(tbl, c->auxA + c->b - 30);
        } else {
            c->vAL = __MIXGetVolume(tbl, c->fader + c->auxA + c->f);
            c->vAR = __MIXGetVolume(tbl, c->fader + c->auxA + c->f);
            c->vAS = __MIXGetVolume(tbl, c->fader + c->auxA + c->b - 30);
        }

        if (c->mode & 2) {
            c->vBL = __MIXGetVolume(tbl, c->auxB + c->f);
            c->vBR = __MIXGetVolume(tbl, c->auxB + c->f);
            c->vBS = __MIXGetVolume(tbl, c->auxB + c->b - 30);
        } else {
            c->vBL = __MIXGetVolume(tbl, c->fader + c->auxB + c->f);
            c->vBR = __MIXGetVolume(tbl, c->fader + c->auxB + c->f);
            c->vBS = __MIXGetVolume(tbl, c->fader + c->auxB + c->b - 30);
        }
        break;
    case MIX_SOUND_MODE_STEREO:
    case MIX_SOUND_MODE_SURROUND:
        c->vL = __MIXGetVolume(tbl, c->fader + c->l + c->f);
        c->vR = __MIXGetVolume(tbl, c->fader + c->r + c->f);
        c->vS = __MIXGetVolume(tbl, c->fader + c->b - 30);

        if (c->mode & 1) {
            c->vAL = __MIXGetVolume(tbl, c->auxA + c->l + c->f);
            c->vAR = __MIXGetVolume(tbl, c->auxA + c->r + c->f);
            c->vAS = __MIXGetVolume(tbl, c->auxA + c->b - 30);
        } else {
            c->vAL = __MIXGetVolume(tbl, c->fader + c->auxA + c->l + c->f);
            c->vAR = __MIXGetVolume(tbl, c->fader + c->auxA + c->r + c->f);
            c->vAS = __MIXGetVolume(tbl, c->fader + c->auxA + c->b - 30);
        }

        if (c->mode & 2) {
            c->vBL = __MIXGetVolume(tbl, c->auxB + c->l + c->f);
            c->vBR = __MIXGetVolume(tbl, c->auxB + c->r + c->f);
            c->vBS = __MIXGetVolume(tbl, c->auxB + c->b - 30);
        } else {
            c->vBL = __MIXGetVolume(tbl, c->fader + c->auxB + c->l + c->f);
            c->vBR = __MIXGetVolume(tbl, c->fader + c->auxB + c->r + c->f);
            c->vBS = __MIXGetVolume(tbl, c->fader + c->auxB + c->b - 30);
        }
        break;
    case MIX_SOUND_MODE_DPL2:
        c->vL = __MIXGetVolume(tbl, c->fader + c->l + c->f);
        c->vR = __MIXGetVolume(tbl, c->fader + c->r + c->f);
        c->vBL = __MIXGetVolume(tbl, c->fader + c->l1 + c->b);
        c->vBR = __MIXGetVolume(tbl, c->fader + c->r1 + c->b);

        if (c->mode & 1) {
            c->vAL = __MIXGetVolume(tbl, c->auxA + c->l + c->f);
            c->vAR = __MIXGetVolume(tbl, c->auxA + c->r + c->f);
            c->vAS = __MIXGetVolume(tbl, c->auxA + c->l1 + c->b);
            c->vBS = __MIXGetVolume(tbl, c->auxA + c->r1 + c->b);
        } else {
            c->vAL = __MIXGetVolume(tbl, c->fader + c->auxA + c->l + c->f);
            c->vAR = __MIXGetVolume(tbl, c->fader + c->auxA + c->r + c->f);
            c->vAS = __MIXGetVolume(tbl, c->fader + c->auxA + c->l1 + c->b);
            c->vBS = __MIXGetVolume(tbl, c->fader + c->auxA + c->r1 + c->b);
        }

        mixerCtrl |= 0x4000;
        break;
    }

    old = OSDisableInterrupts();
    axvpb->pb.ve.currentVolume = c->v;
    axvpb->pb.ve.currentDelta = 0;

    p = (u16*)&axvpb->pb.mix;

    if ((*p++ = c->vL))
        mixerCtrl |= 0x1;
    *p++ = 0;

    if ((*p++ = c->vR))
        mixerCtrl |= 0x2;
    *p++ = 0;

    if ((*p++ = c->vAL))
        mixerCtrl |= 0x10;
    *p++ = 0;

    if ((*p++ = c->vAR))
        mixerCtrl |= 0x20;
    *p++ = 0;

    if ((*p++ = c->vBL))
        mixerCtrl |= 0x200;
    *p++ = 0;

    if ((*p++ = c->vBR))
        mixerCtrl |= 0x400;
    *p++ = 0;

    if ((*p++ = c->vBS))
        mixerCtrl |= 0x1000;
    *p++ = 0;

    if ((*p++ = c->vS))
        mixerCtrl |= 0x4;
    *p++ = 0;

    if ((*p++ = c->vAS))
        mixerCtrl |= 0x80;
    *p++ = 0;

    axvpb->pb.mixerCtrl = mixerCtrl;
    axvpb->sync |= (AX_SYNC_FLAG_COPYMXRCTRL | AX_SYNC_FLAG_COPYAXPBMIX | AX_SYNC_FLAG_COPYVOL);
    OSRestoreInterrupts(old);
}
