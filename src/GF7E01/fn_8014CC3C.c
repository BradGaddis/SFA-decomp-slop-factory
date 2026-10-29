#include <dolphin.h>
#include <dolphin/mix.h>

#define MIX_SOUND_MODE_MONO 0
#define MIX_SOUND_MODE_STEREO 1
#define MIX_SOUND_MODE_SURROUND 2
#define MIX_SOUND_MODE_DPL2 3

#define AX_MAX_VOICES 64

typedef struct MIXData {
    u16 volume[965];
    int panTable[128];
    s16 dpl2Front[128];
    s16 dpl2Rear[128];
    u8 aiVolume[50];
} MIXData;

extern MIXData lbl_80269030;
extern MIXChannel lbl_802F8020[64];
extern int lbl_80386858;
extern int lbl_8038685C;
extern u32 lbl_80386860;

extern void fn_80143ABC(u8 vol);
extern void fn_80143AE8(u8 vol);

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

void fn_8014CC3C(void) {
    int i;
    int setNewMixLevel;
    int setNewInputLevel;
    MIXChannel* c;
    AXVPB* axvpb;
    u16 mixerCtrl;
    u16* p;
    MIXData* tbl;

    tbl = &lbl_80269030;

    for (i = 0; i < AX_MAX_VOICES; i++) {
        setNewInputLevel = 0;
        setNewMixLevel = 0;

        c = &lbl_802F8020[i];
        axvpb = c->axvpb;

        if (axvpb) {
            mixerCtrl = 0;

            if (c->mode & 0x20000000) {
                c->v = c->v1;
                c->mode &= ~0x20000000;
                setNewInputLevel = TRUE;
            }

            if (c->mode & 0x10000000) {
                if (c->mode & 4) {
                    c->v1 = 0;
                } else {
                    c->v1 = __MIXGetVolume(tbl, c->input);
                }

                c->mode &= ~0x10000000;
                c->mode |= 0x20000000;
                setNewInputLevel = TRUE;
            }

            if (c->mode & 0x80000000) {
                c->vL = c->vL1;
                c->vR = c->vR1;
                c->vS = c->vS1;
                c->vAL = c->vAL1;
                c->vAR = c->vAR1;
                c->vAS = c->vAS1;
                c->vBL = c->vBL1;
                c->vBR = c->vBR1;
                c->vBS = c->vBS1;

                c->mode &= ~0x80000000;
                setNewMixLevel = TRUE;
            }

            if (c->mode & 0x40000000) {
                switch(lbl_80386860) {
                case MIX_SOUND_MODE_MONO:
                    c->vL1 = __MIXGetVolume(tbl, c->fader + c->f);
                    c->vR1 = __MIXGetVolume(tbl, c->fader + c->f);
                    c->vS1 = __MIXGetVolume(tbl, c->fader + c->b - 30);

                    if (c->mode & 1) {
                        c->vAL1 = __MIXGetVolume(tbl, c->auxA + c->f);
                        c->vAR1 = __MIXGetVolume(tbl, c->auxA + c->f);
                        c->vAS1 = __MIXGetVolume(tbl, c->auxA + c->b - 30);
                    } else {
                        c->vAL1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->f);
                        c->vAR1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->f);
                        c->vAS1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->b - 30);
                    }

                    if (c->mode & 2) {
                        c->vBL1 = __MIXGetVolume(tbl, c->auxB + c->f);
                        c->vBR1 = __MIXGetVolume(tbl, c->auxB + c->f);
                        c->vBS1 = __MIXGetVolume(tbl, c->auxB + c->b - 30);
                    } else {
                        c->vBL1 = __MIXGetVolume(tbl, c->fader + c->auxB + c->f);
                        c->vBR1 = __MIXGetVolume(tbl, c->fader + c->auxB + c->f);
                        c->vBS1 = __MIXGetVolume(tbl, c->fader + c->auxB + c->b - 30);
                    }
                    break;
                case MIX_SOUND_MODE_STEREO:
                case MIX_SOUND_MODE_SURROUND:
                    c->vL1 = __MIXGetVolume(tbl, c->fader + c->l + c->f);
                    c->vR1 = __MIXGetVolume(tbl, c->fader + c->r + c->f);
                    c->vS1 = __MIXGetVolume(tbl, c->fader + c->b - 30);

                    if (c->mode & 1) {
                        c->vAL1 = __MIXGetVolume(tbl, c->auxA + c->l + c->f);
                        c->vAR1 = __MIXGetVolume(tbl, c->auxA + c->r + c->f);
                        c->vAS1 = __MIXGetVolume(tbl, c->auxA + c->b - 30);
                    } else {
                        c->vAL1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->l + c->f);
                        c->vAR1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->r + c->f);
                        c->vAS1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->b - 30);
                    }

                    if (c->mode & 2) {
                        c->vBL1 = __MIXGetVolume(tbl, c->auxB + c->l + c->f);
                        c->vBR1 = __MIXGetVolume(tbl, c->auxB + c->r + c->f);
                        c->vBS1 = __MIXGetVolume(tbl, c->auxB + c->b - 30);
                    } else {
                        c->vBL1 = __MIXGetVolume(tbl, c->fader + c->auxB + c->l + c->f);
                        c->vBR1 = __MIXGetVolume(tbl, c->fader + c->auxB + c->r + c->f);
                        c->vBS1 = __MIXGetVolume(tbl, c->fader + c->auxB + c->b - 30);
                    }
                    break;
                case MIX_SOUND_MODE_DPL2:
                    c->vL1 = __MIXGetVolume(tbl, c->fader + c->l + c->f);
                    c->vR1 = __MIXGetVolume(tbl, c->fader + c->r + c->f);
                    c->vBL1 = __MIXGetVolume(tbl, c->fader + c->l1 + c->b);
                    c->vBR1 = __MIXGetVolume(tbl, c->fader + c->r1 + c->b);

                    if (c->mode & 1) {
                        c->vAL1 = __MIXGetVolume(tbl, c->auxA + c->l + c->f);
                        c->vAR1 = __MIXGetVolume(tbl, c->auxA + c->r + c->f);
                        c->vAS1 = __MIXGetVolume(tbl, c->auxA + c->l1 + c->b);
                        c->vBS1 = __MIXGetVolume(tbl, c->auxA + c->r1 + c->b);
                    } else {
                        c->vAL1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->l + c->f);
                        c->vAR1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->r + c->f);
                        c->vAS1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->l1 + c->b);
                        c->vBS1 = __MIXGetVolume(tbl, c->fader + c->auxA + c->r1 + c->b);
                    }

                    mixerCtrl |= 0x4000;
                    break;
                }

                c->mode &= ~0x40000000;
                c->mode |= 0x80000000;
                setNewMixLevel = TRUE;
            }

            if (setNewInputLevel) {
                axvpb->pb.ve.currentVolume = c->v;
                axvpb->pb.ve.currentDelta = (s16)((c->v1 - c->v) / 160);
                axvpb->sync |= 0x200;
            }

            if (setNewMixLevel) {
                p = (u16*)&axvpb->pb.mix;

                if ((*p++ = c->vL))
                    mixerCtrl |= 0x1;

                if ((*p++ = (u16)((c->vL1 - c->vL) / 160)))
                    mixerCtrl |= 0x8;

                if ((*p++ = c->vR))
                    mixerCtrl |= 0x2;

                if ((*p++ = (u16)((c->vR1 - c->vR) / 160)))
                    mixerCtrl |= 0x8;

                if ((*p++ = c->vAL))
                    mixerCtrl |= 0x10;

                if ((*p++ = (u16)((c->vAL1 - c->vAL) / 160)))
                    mixerCtrl |= 0x40;

                if ((*p++ = c->vAR))
                    mixerCtrl |= 0x20;

                if ((*p++ = (u16)((c->vAR1 - c->vAR) / 160)))
                    mixerCtrl |= 0x40;

                if ((*p++ = c->vBL))
                    mixerCtrl |= 0x200;

                if ((*p++ = (u16)((c->vBL1 - c->vBL) / 160)))
                    mixerCtrl |= 0x800;

                if ((*p++ = c->vBR))
                    mixerCtrl |= 0x400;

                if ((*p++ = (u16)((c->vBR1 - c->vBR) / 160)))
                    mixerCtrl |= 0x800;

                if ((*p++ = c->vBS))
                    mixerCtrl |= 0x1000;

                if ((*p++ = (u16)((c->vBS1 - c->vBS) / 160)))
                    mixerCtrl |= 0x2000;

                if ((*p++ = c->vS))
                    mixerCtrl |= 0x4;

                if ((*p++ = (u16)((c->vS1 - c->vS) / 160)))
                    mixerCtrl |= 0x8;

                if ((*p++ = c->vAS))
                    mixerCtrl |= 0x80;

                if ((*p++ = (u16)((c->vAS1 - c->vAS) / 160)))
                    mixerCtrl |= 0x100;

                axvpb->pb.mixerCtrl = mixerCtrl;
                axvpb->sync |= 0x12;
            }
        }
    }

    if (lbl_8038685C > lbl_80386858) {
        lbl_80386858++;
        fn_80143ABC(tbl->aiVolume[lbl_80386858]);
        fn_80143AE8(tbl->aiVolume[lbl_80386858]);
    } else if (lbl_8038685C < lbl_80386858) {
        lbl_80386858--;
        fn_80143ABC(tbl->aiVolume[lbl_80386858]);
        fn_80143AE8(tbl->aiVolume[lbl_80386858]);
    }
}
