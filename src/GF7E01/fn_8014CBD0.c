#include <dolphin.h>
#include <dolphin/mix.h>

extern MIXChannel lbl_802F8020[64];
extern void fn_8014BB88(MIXChannel* channel);

void fn_8014CBD0(AXVPB* p, int pan) {
    MIXChannel* channel;

    channel = &lbl_802F8020[p->index];
    if (pan < 0) {
        pan = 0;
    } else if (pan > 0x7F) {
        pan = 0x7F;
    }
    channel->pan = pan;
    fn_8014BB88(channel);
    channel->mode |= 0x40000000;
}
