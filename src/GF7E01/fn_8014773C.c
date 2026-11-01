/* AXSPB.c: shipped SDK source, reproduced as the retail object fn_8014773C.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __AXPrintStudio fn_8014773C
#define __AXSpbAL lbl_80386810
#define __AXSpbAR lbl_80386814
#define __AXSpbAS lbl_80386818
#define __AXSpbAAL lbl_8038681C
#define __AXSpbAAR lbl_80386820
#define __AXSpbAAS lbl_80386824
#define __AXSpbABL lbl_80386828
#define __AXSpbABR lbl_8038682C
#define __AXSpbABS lbl_80386830

#include <dolphin.h>
#include <dolphin/ax.h>
#include "__ax.h"

void __AXDepopFade(s32* hostSum, s32* dspVolume, s16* dspDelta);
static AXSPB __AXStudio ATTRIBUTE_ALIGN(32);
static s32 __AXSpbAL;
static s32 __AXSpbAR;
static s32 __AXSpbAS;
static s32 __AXSpbAAL;
static s32 __AXSpbAAR;
static s32 __AXSpbAAS;
static s32 __AXSpbABL;
static s32 __AXSpbABR;
static s32 __AXSpbABS;
void __AXDepopFade(s32* hostSum, s32* dspVolume, s16* dspDelta) {
    int frames;
    s32 delta;

    frames = *hostSum / 160;

    if (frames) {
        delta = *hostSum / 160;
        if (delta > 0x14) {
            delta = 0x14;
        }
        if (delta < -0x14) {
            delta = -0x14;
        }
        *dspVolume = *hostSum;
        *hostSum -= delta* 0xA0;
        *dspDelta = delta * -1;
        return;
    }

    *hostSum = 0;
    *dspVolume = 0;
    *dspDelta = 0;
}


void __AXPrintStudio(void) {
    __AXDepopFade(&__AXSpbAL, (void*)&__AXStudio.dpopLHi, &__AXStudio.dpopLDelta);
    __AXDepopFade(&__AXSpbAR, (void*)&__AXStudio.dpopRHi, &__AXStudio.dpopRDelta);
    __AXDepopFade(&__AXSpbAS, (void*)&__AXStudio.dpopSHi, &__AXStudio.dpopSDelta);
    __AXDepopFade(&__AXSpbAAL, (void*)&__AXStudio.dpopALHi, &__AXStudio.dpopALDelta);
    __AXDepopFade(&__AXSpbAAR, (void*)&__AXStudio.dpopARHi, &__AXStudio.dpopARDelta);
    __AXDepopFade(&__AXSpbAAS, (void*)&__AXStudio.dpopASHi, &__AXStudio.dpopASDelta);
    __AXDepopFade(&__AXSpbABL, (void*)&__AXStudio.dpopBLHi, &__AXStudio.dpopBLDelta);
    __AXDepopFade(&__AXSpbABR, (void*)&__AXStudio.dpopBRHi, &__AXStudio.dpopBRDelta);
    __AXDepopFade(&__AXSpbABS, (void*)&__AXStudio.dpopBSHi, &__AXStudio.dpopBSDelta);
    DCFlushRange(&__AXStudio, sizeof(__AXStudio));
}
