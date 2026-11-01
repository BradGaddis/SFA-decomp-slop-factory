/* AXVPB.c: shipped SDK source, reproduced as the retail object fn_80148610.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __AXVPBInit fn_80148610
#define __AXMaxDspCycles lbl_80386838
#define __AXRecDspCycles lbl_8038683C

#include <dolphin.h>
#include <dolphin/ax.h>
#include "fake_tgmath.h"
#include "__ax.h"

void __AXSetPBDefault(AXVPB* p);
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
void __AXSetPBDefault(AXVPB* p) {
    p->pb.state = 0;
    p->pb.itd.flag = 0;
    p->sync = 0x2000A4;
    p->updateMS = p->updateCounter = 0;
    p->updateWrite = p->updateData;
    p->pb.update.updNum[0] = p->pb.update.updNum[1] = p->pb.update.updNum[2] = p->pb.update.updNum[3] = p->pb.update.updNum[4] = 0;
    p->pb.lpf.on = 0;
}


void __AXVPBInit(void) {
    u32 i;
    AXPB* ppb;
    AXPBITDBUFFER* ppbi;
    AXPBU* ppbu;
    AXVPB* pvpb;
    u32* p;

#ifdef DEBUG
    OSReport("Initializing AXVPB code module\n");
#endif
    __AXMaxDspCycles = OS_BUS_CLOCK / 400;
    __AXRecDspCycles = 0;

#define BUFFER_MEMSET(buffer, size)    \
    {                                  \
        p = (u32*)&buffer;             \
        for (i = size; i != 0; i--) {  \
            *p = 0;                    \
            p++;                       \
        }                              \
    }

    BUFFER_MEMSET(__AXPB, 0xF40);
    BUFFER_MEMSET(__AXITD, 0x400);
    BUFFER_MEMSET(__AXVPB, 0x22C0);

    for (i = 0; i < AX_MAX_VOICES; i++) {
        ppb = &__AXPB[i];
        ppbi = &__AXITD[i];
        ppbu = &__AXUpdates[i];
        pvpb = &__AXVPB[i];

        ASSERTLINE(913, (u32)ppb ^ 0x1F);
        ASSERTLINE(914, (u32)ppbi ^ 0x1F);
        ASSERTLINE(915, (u32)ppbu ^ 0x1F);

        pvpb->index = i;
        pvpb->updateWrite = pvpb->updateData;
        pvpb->itdBuffer = ppbi;
        __AXSetPBDefault(pvpb);

        if (i == 0x3F) {
            pvpb->pb.nextHi = pvpb->pb.nextLo = ppb->nextHi = ppb->nextLo = 0;
        } else {
            pvpb->pb.nextHi = (u16)(  (u32)((char*)ppb + sizeof(AXPB)) >> 16 );
            pvpb->pb.nextLo = (u16)(  (u32)((char*)ppb + sizeof(AXPB)) );
            ppb->nextHi = (u16)(  (u32)((char*)ppb + sizeof(AXPB)) >> 16 );
            ppb->nextLo = (u16)(  (u32)((char*)ppb + sizeof(AXPB)) );
        }

        pvpb->pb.currHi = (u16)(((u32)ppb) >> 16);
        pvpb->pb.currLo = (u16)((u32)ppb);
        ppb->currHi = (u16)(((u32)ppb) >> 16);
        ppb->currLo = (u16)((u32)ppb);
        pvpb->pb.itd.bufferHi = (u16)(((u32)ppbi) >> 16);
        pvpb->pb.itd.bufferLo = (u16)((u32)ppbi);
        ppb->itd.bufferHi = (u16)(((u32)ppbi) >> 16);
        ppb->itd.bufferLo = (u16)((u32)ppbi);
        pvpb->pb.update.dataHi = (u16)(((u32)ppbu) >> 16);
        pvpb->pb.update.dataLo = (u16)((u32)ppbu);
        ppb->update.dataHi = (u16)(((u32)ppbu) >> 16);
        ppb->update.dataLo = (u16)((u32)ppbu);

        pvpb->priority = 1;
        __AXPushFreeStack(pvpb);
    }

    DCFlushRange(__AXPB, sizeof(__AXPB));
}
