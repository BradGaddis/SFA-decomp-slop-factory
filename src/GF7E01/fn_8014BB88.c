#include <dolphin.h>
#include <dolphin/mix.h>

#define MIX_SOUND_MODE_DPL2 3

typedef struct MIXData {
    u16 volume[965];
    int panTable[128];
    s16 dpl2Front[128];
    s16 dpl2Rear[128];
} MIXData;

extern MIXData lbl_80269030;
extern u32 lbl_80386860;

void fn_8014BB88(MIXChannel* channel) {
    int pan, span;
    int ipan, ispan;
    MIXData* tbl;

    tbl = &lbl_80269030;

    pan = channel->pan;
    ipan = 127 - pan;
    span = channel->span;
    ispan = 127 - span;

    if (lbl_80386860 == MIX_SOUND_MODE_DPL2) {
        channel->l = tbl->dpl2Front[pan];
        channel->r = tbl->dpl2Front[ipan];
        channel->f = tbl->dpl2Front[ispan];
        channel->b = tbl->dpl2Front[span];
        channel->l1 = tbl->dpl2Rear[ipan];
        channel->r1 = tbl->dpl2Rear[pan];
    } else {
        channel->l = tbl->panTable[pan];
        channel->r = tbl->panTable[ipan];
        channel->f = tbl->panTable[ispan];
        channel->b = tbl->panTable[span];
    }
}
