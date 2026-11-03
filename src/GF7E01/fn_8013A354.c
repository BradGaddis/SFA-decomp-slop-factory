#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"


extern OSAlarm lbl_802DE430[4];
extern SIPacket Packet_802DE3B0[4];
int fn_80139D9C(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes, SICallback callback);

 void fn_8013A354(OSAlarm* alarm, OSContext* context) {
    s32 chan;
    SIPacket* packet;

    chan = (s32)(alarm - lbl_802DE430);
    ASSERTLINE(1002, 0 <= chan && chan < SI_MAX_CHAN);

    packet = &Packet_802DE3B0[chan];
    if (packet->chan != -1) {
        ASSERTLINE(1006, packet->fire <= __OSGetSystemTime());

        if (fn_80139D9C(packet->chan, packet->output, packet->outputBytes, packet->input, packet->inputBytes, packet->callback)) {
            packet->chan = -1;
        }
    }
}
