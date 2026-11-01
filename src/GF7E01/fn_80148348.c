/* AXVPB.c: shipped SDK source, reproduced as the retail object fn_80148348.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __AXSyncPBs fn_80148348
#define __AXServiceVPB fn_80147BFC
#define __AXNumVoices lbl_80386840
#define __AXMaxDspCycles lbl_80386838
#define __AXRecDspCycles lbl_8038683C

#include <dolphin.h>
#include <dolphin/ax.h>
#include "fake_tgmath.h"
#include "__ax.h"

void __AXDumpVPB(AXVPB* pvpb);
void __AXServiceVPB(AXVPB* pvpb);
extern void __AXServiceVPB(AXVPB* pvpb);
static u32 __AXSrcCycles[5] = {
    0x00000DF8,
    0x00000F78,
    0x000014B8,
    0x000019F8,
    0x000019F8
};
static u32 __AXMainMixCycles[16] = {
    0x00000000, 0x000002F8, 0x000002F8,
	0x000005BE, 0x000002F8, 0x000005F0,
	0x000005F0, 0x000008B6, 0x00000000,
	0x000004F1, 0x000004F1, 0x000009A6,
	0x000004F1, 0x000009E2, 0x000009E2,
	0x00000E97
};
static u32 __AXAuxMixCycles[32] = {
    0x00000000, 0x000002F8, 0x000002F8,
	0x000005BE, 0x00000000, 0x000004F1,
	0x000004F1, 0x000009A6, 0x000002F8,
	0x000005F0, 0x000005F0, 0x000008B6,
	0x000002F8, 0x000007E9, 0x000007E9,
	0x00000C9E, 0x00000000, 0x000002F8,
	0x000002F8, 0x000005BE, 0x00000000,
	0x000004F1, 0x000004F1, 0x000009A6,
	0x000004F1, 0x000007E9, 0x000007E9,
	0x00000AAF, 0x000004F1, 0x000009E2,
	0x000009E2, 0x00000E97
};
static AXPB __AXPB[AX_MAX_VOICES] ATTRIBUTE_ALIGN(32);
static AXPBITDBUFFER __AXITD[AX_MAX_VOICES] ATTRIBUTE_ALIGN(32);
static AXPBU __AXUpdates[AX_MAX_VOICES] ATTRIBUTE_ALIGN(32);
static AXVPB __AXVPB[AX_MAX_VOICES];
static u32 __AXMaxDspCycles;
static u32 __AXRecDspCycles;
static u32 __AXNumVoices;
void __AXDumpVPB(AXVPB* pvpb) {
    AXPB* ppbDsp;

    ppbDsp = &__AXPB[pvpb->index];
    if (ppbDsp->state == 1) {
        __AXDepopVoice(ppbDsp);
    }
    pvpb->pb.state = ppbDsp->state = ppbDsp->update.updNum[0] 
        = ppbDsp->update.updNum[1] = ppbDsp->update.updNum[2] 
        = ppbDsp->update.updNum[3] = ppbDsp->update.updNum[4] = 0;
    __AXPushCallbackStack(pvpb);
}


void __AXSyncPBs(u32 lessDlpfycles) {
    u32 cycles;
    u32 i;
    AXVPB* pvpb;

    __AXNumVoices = 0;
    DCInvalidateRange(__AXPB, sizeof(__AXPB));
    DCInvalidateRange(__AXITD, sizeof(__AXITD));
    cycles = (__AXGetCommandListCycles() + 0x10000) - 0x55F0 + lessDlpfycles;

    for (i = 31; i; i--) {
        for (pvpb = __AXGetStackHead(i); pvpb; pvpb = pvpb->next) {
            if (pvpb->depop != 0) {
                __AXDepopVoice(&__AXPB[pvpb->index]);
            }

            if ((pvpb->pb.state == 1) || (pvpb->updateCounter != 0)) {
                if (pvpb->pb.srcSelect != 2) {
                    cycles += __AXSrcCycles[pvpb->pb.src.ratioHi];
                }

                if (pvpb->pb.lpf.on) {
                    cycles += 555;
                }

                cycles += __AXMainMixCycles[pvpb->pb.mixerCtrl & 0xF] + __AXAuxMixCycles[(pvpb->pb.mixerCtrl >> 4) & 0x1F] + __AXAuxMixCycles[(pvpb->pb.mixerCtrl >> 9) & 0x1F] + 0x8C;
                if (__AXMaxDspCycles > cycles) {
                    __AXServiceVPB(pvpb);
                } else {
                    __AXDumpVPB(pvpb);
                }
            } else {
                __AXServiceVPB(pvpb);
            }

            pvpb->sync = 0;
            pvpb->depop = 0;
            pvpb->updateMS = pvpb->updateCounter = 0;
            pvpb->updateWrite = pvpb->updateData;
        }
    }

    __AXRecDspCycles = cycles;
    for (pvpb = __AXGetStackHead(0); pvpb; pvpb = pvpb->next) {
        if (pvpb->depop != 0) {
            __AXDepopVoice(&__AXPB[pvpb->index]);
        }
        pvpb->depop = 0;
        __AXPB[pvpb->index].state = __AXPB[pvpb->index].update.updNum[0] = __AXPB[pvpb->index].update.updNum[1] 
                                  = __AXPB[pvpb->index].update.updNum[2] = __AXPB[pvpb->index].update.updNum[3] 
                                  = __AXPB[pvpb->index].update.updNum[4] = 0;
    }

    DCFlushRange(__AXPB, sizeof(__AXPB));
    DCFlushRange(__AXITD, sizeof(__AXITD));
    DCFlushRange(__AXUpdates, sizeof(__AXUpdates));
}
