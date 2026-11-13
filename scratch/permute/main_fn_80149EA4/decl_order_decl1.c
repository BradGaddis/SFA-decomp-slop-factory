/* reverb_std.c: ReverbSTDCreate, reproduced from the shipped SDK source
 * (src/sdk/axfx/reverb_std.c).  The retail TU inlined DLcreate/DLsetdelay into
 * this function, which is exactly what the SDK source does because both are
 * static and used once.  ReverbSTDFree is a separate split unit (fn_8014A8BC). */
#include <dolphin.h>
#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include <dolphin/os.h>
#include "fake_tgmath.h"

extern void* (*__AXFXAlloc)(u32);
extern void (*__AXFXFree)(void*);
extern int fn_8014A8BC(AXFX_REVSTD_WORK* rv);

static inline void DLsetdelay(AXFX_REVSTD_DELAYLINE* dl, s32 lag);
static inline int DLcreate(AXFX_REVSTD_DELAYLINE* dl, s32 max_length);

static inline void DLsetdelay(AXFX_REVSTD_DELAYLINE* dl, s32 lag) {
    dl->outPoint = dl->inPoint - (lag * 4);
    while (dl->outPoint < 0) {
        dl->outPoint += dl->length;
    }
}

static inline int DLcreate(AXFX_REVSTD_DELAYLINE* dl, s32 max_length) {
    dl->length = (max_length * 4);
    dl->inputs = __AXFXAlloc(max_length * 4);
    if (dl->inputs == NULL) {
        return 0;
    }

    memset(dl->inputs, 0, max_length * 4);
    dl->lastOutput = 0.0f;
    DLsetdelay(dl, max_length >> 1);
    dl->inPoint = 0;
    dl->outPoint = 0;
    return 1;
}

int fn_80149EA4(AXFX_REVSTD_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 predelay) {
    u8 k;
    u8 i;
    static s32 lens[4] = {
        0x000006FD,
        0x000007CF,
        0x000001B1,
        0x00000095,
    };

    if ((coloration < 0.0f) || (coloration > 1.0f)
        || (time < 0.01f) || (time > 10.0f)
        || (mix < 0.0f) || (mix > 1.0f)
        || (damping < 0.0f) || (damping > 1.0f)
        || (predelay < 0.0f) || (predelay > 0.1f)) {
        return 0;
    }

    memset(rv, 0, sizeof(AXFX_REVSTD_WORK));

    for (k = 0; k < 3; k++) {
        for (i = 0; i < 2; i++) {
            if (DLcreate(&rv->C[i + (k * 2)], lens[i] + 2) == 0) {
                fn_8014A8BC(rv);
                return 0;
            }
            DLsetdelay(&rv->C[i + (k * 2)], lens[i]);
            rv->combCoef[i + (k * 2)] = powf(10.0f, (lens[i] * -3) / (32000.0f * time));
        }

        for (i = 0; i < 2; i++) {
            if (DLcreate(&rv->AP[i + (k * 2)], lens[i + 2] + 2) == 0) {
                fn_8014A8BC(rv);
                return 0;
            }
            DLsetdelay(&rv->AP[i + (k * 2)], lens[i + 2]);
        }
        rv->lpLastout[k] = 0.0f;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = (1.0f - (0.05f + (0.8f * rv->damping)));

    if (0.0f != predelay) {
        rv->preDelayTime = (32000.0f * predelay);
        for (i = 0; i < 3; i++) {
            rv->preDelayLine[i] = __AXFXAlloc(rv->preDelayTime * 4);
            if (rv->preDelayLine[i] == NULL) {
                fn_8014A8BC(rv);
                return 0;
            }
            memset(rv->preDelayLine[i], 0, rv->preDelayTime * 4);
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for (i = 0; i < 3; i++) {
            rv->preDelayPtr[i] = 0;
            rv->preDelayLine[i] = 0;
        }
    }

    return 1;
}
