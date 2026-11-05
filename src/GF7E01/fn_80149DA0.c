/* AXFXReverbHiCallback / reverb_hi.c at GC/1.2.5n -O4,p -opt nopeephole: the peephole pass
 * is what turned retail's `mr rD,rS` into `addi rD,rS,0` and deleted its two branch-to-next
 * instructions, which is why the same body at plain -O4,p is 252 B and not retail's 260 B. */
#define AXFXReverbHiCallback fn_80149DA0
#include <dolphin.h>
#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include "fake_tgmath.h"

#include "__axfx.h"

// prototypes
static void DLsetdelay(AXFX_REVHI_DELAYLINE* dl, s32 lag);
static int DLcreate(AXFX_REVHI_DELAYLINE* dl, s32 max_length);
static void DLdelete(AXFX_REVHI_DELAYLINE* dl);
static int ReverbHICreate(AXFX_REVHI_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk);
static int ReverbHIModify(AXFX_REVHI_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk);
void HandleReverb(s32* sptr, AXFX_REVHI_WORK* rv, s32 k);
static void ReverbHICallback(s32* left, s32* right, s32* surround, AXFX_REVHI_WORK* rv);
static void ReverbHIFree(AXFX_REVHI_WORK* rv);

static void DLsetdelay(AXFX_REVHI_DELAYLINE* dl, s32 lag) {
    dl->outPoint = dl->inPoint - (lag * 4);
    while (dl->outPoint < 0) {
        dl->outPoint += dl->length;
    }
}

static int DLcreate(AXFX_REVHI_DELAYLINE* dl, s32 max_length) {
    dl->length = (max_length * 4);
    dl->inputs = __AXFXAlloc(max_length << 2);
	ASSERTMSGLINE(51, dl->inputs, "Can't allocate the memory.");
	if (dl->inputs == NULL) {
		return 0;
	}

    memset(dl->inputs, 0, max_length << 2);
    dl->lastOutput = 0.0f;
    DLsetdelay(dl, max_length >> 1);
    dl->inPoint = 0;
    dl->outPoint = 0;
	return 1;
}

static void DLdelete(AXFX_REVHI_DELAYLINE* dl) {
    __AXFXFree(dl->inputs);
}

static int ReverbHICreate(AXFX_REVHI_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk) {
    u8 i;
    u8 k;
    static s32 lens[8] = {
        0x000006FD,
        0x000007CF,
        0x0000091D,
        0x000001B1,
        0x00000095,
        0x0000002F,
        0x00000049,
        0x00000043
    };

	ASSERTMSGLINE(105, coloration >= 0.0f && coloration <= 1.0f &&
				  time >= 0.01f && time <= 10.0f &&
				  mix >= 0.0f && mix <= 1.0f &&
				  crosstalk >= 0.0f && crosstalk <= 1.0f &&
				  damping >= 0.0f && damping <= 1.0f &&
				  preDelay >= 0.0f && preDelay <= 0.1f,
				  "The value of specified parameter is out of range.");

    if ((coloration < 0.0f ) || (coloration > 1.0f )
     || (time       < 0.01f) || (time       > 10.0f)
     || (mix        < 0.0f ) || (mix        > 1.0f )
     || (crosstalk  < 0.0f ) || (crosstalk  > 1.0f )
     || (damping    < 0.0f ) || (damping    > 1.0f )
     || (preDelay   < 0.0f ) || (preDelay   > 0.1f )) {
        return 0;
    }

    memset(rv, 0, sizeof(AXFX_REVHI_WORK));

    for (k = 0; k < 3; k++) {
        for (i = 0; i < 3; i++) {
            if (DLcreate(&rv->C[i + (k * 3)], lens[i] + 2) == 0) {
				ReverbHIFree(rv);
				return 0;
			}

            DLsetdelay(&rv->C[i + (k * 3)], lens[i]);
            rv->combCoef[i + (k * 3)] = powf(10.0f, (lens[i] * -3) / (32000.0f * time));
        }

        for (i = 0; i < 2; i++) {
            if (DLcreate(&rv->AP[i + (k * 3)], lens[i + 3] + 2) == 0) {
				ReverbHIFree(rv);
				return 0;
			}
            DLsetdelay(&rv->AP[i + (k * 3)], lens[i + 3]);
        }

        if (DLcreate(&rv->AP[2 + (k * 3)], lens[k + 5] + 2) == 0) {
			ReverbHIFree(rv);
			return 0;
		}
        DLsetdelay(&rv->AP[2 + (k * 3)], lens[k + 5]);
        rv->lpLastout[k] = 0.0f;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->crosstalk = crosstalk;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = (1.0f - (0.05f + (0.8f * rv->damping)));

    if (0.0f != preDelay) {
        rv->preDelayTime = (32000.0f * preDelay);
        for(i = 0; i < 3; i++) {
            rv->preDelayLine[i] = __AXFXAlloc(rv->preDelayTime * 4);
			ASSERTMSGLINE(173, rv->preDelayLine[i], "Can't allocate the memory.");
			if (rv->preDelayLine[i] == NULL) {
				ReverbHIFree(rv);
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

static int ReverbHIModify(AXFX_REVHI_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk) {
    u8 i;

	ASSERTMSGLINE(209, coloration >= 0.0f && coloration <= 1.0f &&
				  time >= 0.01f && time <= 10.0f &&
				  mix >= 0.0f && mix <= 1.0f &&
				  crosstalk >= 0.0f && crosstalk <= 1.0f &&
				  damping >= 0.0f && damping <= 1.0f &&
				  preDelay >= 0.0f && preDelay <= 0.1f,
				  "The value of specified parameter is out of range.");

    if ((coloration < 0.0f ) || (coloration > 1.0f  )
     || (time       < 0.01f) || (time       > 10.0f )
     || (mix        < 0.0f ) || (mix        > 1.0f  )
     || (crosstalk  < 0.0f ) || (crosstalk  > 1.0f  )
     || (damping    < 0.0f ) || (damping    > 1.0f  )
     || (preDelay   < 0.0f ) || (preDelay   > 0.1f)) {
        return 0;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->crosstalk = crosstalk;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = (1.0f - (0.05f + (0.8f * rv->damping)));

    for (i = 0; i < 9; i++) {
        DLdelete(&rv->AP[i]);
    }

    for (i = 0; i < 9; i++) {
        DLdelete(&rv->C[i]);
    }

    if (rv->preDelayTime) {
        for (i = 0; i < 3; i++) {
            __AXFXFree(rv->preDelayLine[i]);
        }
    }

    return ReverbHICreate(rv, coloration, time, mix, damping, preDelay, crosstalk);
}

const static double i2fMagic = 4503601774854144.0;
const static f32 value1_0 = 1.0f;
const static f32 value0_3 = 0.3f;
const static f32 value0_6 = 0.6f;

/* shipped hand-written assembly body, reproduced as a call: the body is a separate
 * function retail placed in its own unit, so a prototype is what this TU needs. */
void DoCrossTalk(s32* l, s32* r, f32 cross, f32 invcross);

/* shipped hand-written assembly body, reproduced as a call: the body is a separate
 * function retail placed in its own unit, so a prototype is what this TU needs. */
void HandleReverb(s32* sptr, AXFX_REVHI_WORK* rv, s32 k);

static void ReverbHICallback(s32* left, s32* right, s32* surround, AXFX_REVHI_WORK* rv) {
    u8 k;

    for (k = 0; k < 3; k++) {
        switch(k) {
		case 0:
			if (0.0f != rv->crosstalk) {
				DoCrossTalk(left, right, 0.5f * rv->crosstalk, 1.0f - (0.5f * rv->crosstalk));
			}
			HandleReverb(left, rv, 0);
			break;
		case 1:
			HandleReverb(right, rv, 1);
			break;
		case 2:
			HandleReverb(surround, rv, 2);
			break;
        }
    }
}

static void ReverbHIFree(AXFX_REVHI_WORK* rv) {
    u8 i;

    for (i = 0; i < 9; i++) {
		if (rv->AP[i].inputs != 0) {
			DLdelete(&rv->AP[i]);
			rv->AP[i].inputs = NULL;
		}
    }

    for (i = 0; i < 9; i++) {
		if (rv->C[i].inputs != 0) {
			DLdelete(&rv->C[i]);
			rv->C[i].inputs = NULL;
		}
    }

    if (rv->preDelayTime) {
        for (i = 0; i < 3; i++) {
			if (rv->preDelayLine[i] != 0) {
				__AXFXFree(rv->preDelayLine[i]);
				rv->preDelayLine[i] = NULL;
			}
        }
    }
}

int AXFXReverbHiInit(AXFX_REVERBHI* rev) {
    int ret;
    BOOL old;

    old = OSDisableInterrupts();
    rev->tempDisableFX = 0;
    ret = ReverbHICreate(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay, rev->crosstalk);
    OSRestoreInterrupts(old);
    return ret;
}

int AXFXReverbHiShutdown(AXFX_REVERBHI* rev) {
    BOOL old;

    old = OSDisableInterrupts();
    ReverbHIFree(&rev->rv);
    OSRestoreInterrupts(old);
    return 1;
}

int AXFXReverbHiSettings(AXFX_REVERBHI* rev) {
	int ret;
    BOOL old;

    old = OSDisableInterrupts();
    rev->tempDisableFX = 1;
    ret = ReverbHIModify(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay, rev->crosstalk);
    rev->tempDisableFX = 0;
    OSRestoreInterrupts(old);
    return ret;
}

void AXFXReverbHiCallback(AXFX_BUFFERUPDATE* bufferUpdate, AXFX_REVERBHI* reverb) {
    if (reverb->tempDisableFX == 0) {
        ReverbHICallback(bufferUpdate->left, bufferUpdate->right, bufferUpdate->surround, &reverb->rv);
    }
}
