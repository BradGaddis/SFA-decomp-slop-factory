/* AXOut.c: shipped SDK source, reproduced as the retail object fn_8014734C.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/ax.h>
#include <dolphin/os.h>
#include "__ax.h"

#define __AXOutInit fn_8014734C
void __AXOutInitDSP(void);
#include <dolphin.h>
#include <dolphin/dsp.h>
#include <dolphin/ax.h>

#include "__ax.h"

static s16 __AXOutBuffer[3][320];
static s32 __AXOutSBuffer[160];
static u16 __AXDramImage[8192];
static DSPTaskInfo __AXDSPTask;
AXPROFILE __AXLocalProfile;

volatile static u32 __AXOutFrame;
volatile static u32 __AXAiDmaFrame;
volatile static u32 __AXOutDspReady;
volatile static OSTime __AXOsTime;
static void (*__AXUserFrameCallback)();
volatile static int __AXDSPInitFlag;
static int __AXDSPDoneFlag;

static volatile u32 __AXDebugSteppingMode;
static OSThreadQueue __AXOutThreadQueue;
static u32 __AXOutputBufferMode;

// prototypes
#define BUFFER_MEMSET(buffer, size)    \
    {                                  \
        u32* p = (u32*)&buffer;        \
        int i;                         \
        for (i = 0; i < size; i++) {   \
            *p = 0;                    \
            p++;                       \
        }                              \
    }

void __AXOutInit(u32 outputBufferMode) {
#ifdef DEBUG
    OSReport("Initializing AXOut code module\n");
#endif
    ASSERTLINE(404, ((u32)&__AXOutBuffer[0][0] & 0x1F) == 0);
    ASSERTLINE(405, ((u32)&__AXOutBuffer[1][0] & 0x1F) == 0);
    ASSERTLINE(406, ((u32)&__AXOutBuffer[2][0] & 0x1F) == 0);
    ASSERTLINE(407, ((u32)&__AXOutSBuffer[0] & 0x1F) == 0);

    __AXOutputBufferMode = outputBufferMode;
    __AXOutFrame = 0;
    __AXAiDmaFrame = 0;
    __AXDebugSteppingMode = 0;

    BUFFER_MEMSET(__AXOutBuffer, 0x1E0);
    DCFlushRange(__AXOutBuffer, sizeof(__AXOutBuffer));

    BUFFER_MEMSET(__AXOutSBuffer, 0xA0);
    DCFlushRange(__AXOutSBuffer, sizeof(__AXOutSBuffer));

    __AXOutInitDSP();
    AIRegisterDMACallback(__AXOutAiCallback);

    if (__AXOutputBufferMode == 1) {
        __AXNextFrame(__AXOutSBuffer, &__AXOutBuffer[2][0]);
    } else {
        __AXNextFrame(__AXOutSBuffer, &__AXOutBuffer[1][0]);
    }

    __AXOutDspReady = 1;
    __AXUserFrameCallback = NULL;

    if (__AXOutputBufferMode == 1) {
        AIInitDMA((u32)&__AXOutBuffer[__AXAiDmaFrame][0], sizeof(__AXOutBuffer[0]));
        __AXAiDmaFrame++;
        __AXAiDmaFrame &= 1;
    } else {
        AIInitDMA((u32)&__AXOutBuffer[__AXOutFrame][0], sizeof(__AXOutBuffer[0]));
    }

    AIStartDMA();
}
