/* mix.c: shipped SDK source, reproduced as the retail object fn_8014BC44.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin.h>
#include <dolphin/mix.h>

#define MIXInit fn_8014BC44
static void __MIXResetChannel(MIXChannel* channel);
void __MIXSetPan(MIXChannel* channel);
extern MIXChannel __MIXChannel[64];
extern int __MIXDvdStreamAttenCurrent;
extern int __MIXDvdStreamAttenUser;
extern u32 __MIXSoundMode;
#include <dolphin.h>
#include <dolphin/mix.h>
static inline void __MIXResetChannel(MIXChannel* channel) {
    channel->mode = 0x50000000;
    channel->input = 0;
    channel->auxA = -0x3C0;
    channel->auxB = -0x3C0;
    channel->fader = 0;
    channel->pan = 0x40;
    channel->span = 0x7F;

    channel->v   = channel->vL  = channel->vR  = channel->vS  = channel->vAL = 
    channel->vAR = channel->vAS = channel->vBL = channel->vBR = channel->vBS = 0;
    
    __MIXSetPan(channel);
}

void MIXInit(void) {
    int i;

    for (i = 0; i < 64; i++) {
        __MIXResetChannel(&__MIXChannel[i]);
    }
    
    __MIXDvdStreamAttenCurrent = 0;
    __MIXDvdStreamAttenUser = 0;
    __MIXSoundMode = MIX_SOUND_MODE_STEREO;
}
