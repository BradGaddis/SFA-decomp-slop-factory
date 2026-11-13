#include <dolphin.h>
#include <dolphin/ax.h>
#include <dolphin/axfx.h>

#undef _DOLPHIN_AX_INTERNAL_H_
#include "__axfx.h"

#define C0 lbl_8038A9C8
#define C1 lbl_8038A9CC
#define C01 lbl_8038A9D0
#define C10 lbl_8038A9D4
#define C001 lbl_8038A9D8
#define C32000 lbl_8038A9DC
#define C005 lbl_8038A9E0
#define C008 lbl_8038A9E4

extern const f32 C0, C1, C01, C10, C001, C32000, C005, C008;
static s32 lens[8] = {0x000006FD,0x000007CF,0x0000091D,0x000001B1,0x00000095,0x0000002F,0x00000049,0x00000043};
#define powf fn_801FFF84
extern f32 fn_801FFF84(f32, f32);
#define __AXFXAlloc lbl_80385878
extern void *(*lbl_80385878)(u32);
void fn_80149B48(AXFX_REVHI_WORK* rv);

static inline void DLsetdelay(AXFX_REVHI_DELAYLINE* dl, s32 lag) {
    dl->outPoint = dl->inPoint - (lag * 4);
    while (dl->outPoint < 0) {
        dl->outPoint += dl->length;
    }
}

static inline int DLcreate(AXFX_REVHI_DELAYLINE* dl, s32 max_length, f32 zero) {
    dl->length = (max_length * 4);
    dl->inputs = __AXFXAlloc(max_length << 2);
    if (dl->inputs == NULL) {
        return 0;
    }

    memset(dl->inputs, 0, max_length << 2);
    dl->lastOutput = zero;
    DLsetdelay(dl, max_length >> 1);
    dl->inPoint = 0;
    dl->outPoint = 0;
    return 1;
}

int fn_80148D18(AXFX_REVHI_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk) {
    u8 i;
    u8 k;
    f32 c0;
    f32 pd;


    if ((coloration < C0 ) || (coloration > C1 )
     || (time       < C01) || (time       > C10)
     || (mix        < C0 ) || (mix        > C1 )
     || (crosstalk  < C0 ) || (crosstalk  > C1 )
     || (damping    < C0 ) || (damping    > C1 )
     || (preDelay   < C0 ) || (preDelay   > C001 )) {
        return 0;
    }

    memset(rv, 0, sizeof(AXFX_REVHI_WORK));
    c0 = C0;
    pd = C32000 * time;

    for (k = 0; k < 3; k++) {
        for (i = 0; i < 3; i++) {
            if (DLcreate(&rv->C[i + (k * 3)], lens[i] + 2, c0) == 0) {
                fn_80149B48(rv);
                return 0;
            }

            DLsetdelay(&rv->C[i + (k * 3)], lens[i]);
            rv->combCoef[i + (k * 3)] = powf(C10, (lens[i] * -3) / pd);
        }

        for (i = 0; i < 2; i++) {
            if (DLcreate(&rv->AP[i + (k * 3)], lens[i + 3] + 2, c0) == 0) {
                fn_80149B48(rv);
                return 0;
            }
            DLsetdelay(&rv->AP[i + (k * 3)], lens[i + 3]);
        }

        if (DLcreate(&rv->AP[2 + (k * 3)], lens[k + 5] + 2, c0) == 0) {
            fn_80149B48(rv);
            return 0;
        }
        DLsetdelay(&rv->AP[2 + (k * 3)], lens[k + 5]);
        rv->lpLastout[k] = c0;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->crosstalk = crosstalk;
    rv->damping = damping;
    if ((rv->damping < C005) != 0) {
        rv->damping = C005;
    }
    rv->damping = (C1 - (C005 + (C008 * rv->damping)));

    if (C0 != preDelay) {
        rv->preDelayTime = (C32000 * preDelay);
        for(i = 0; i < 3; i++) {
            rv->preDelayLine[i] = __AXFXAlloc(rv->preDelayTime * 4);
            if (rv->preDelayLine[i] == NULL) {
                fn_80149B48(rv);
                return 0;
            }

            memset(rv->preDelayLine[i], 0, rv->preDelayTime * 4);
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for(i = 0; i < 3; i++) {
            rv->preDelayPtr[i] = 0;
            rv->preDelayLine[i] = 0;
        }
    }

    return 1;
}
