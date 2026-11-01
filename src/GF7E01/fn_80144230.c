/* ar.c: shipped SDK source, reproduced as the retail object fn_80144230.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/ar.h>
#include <dolphin/os.h>
#include "__ar.h"

#define ARInit fn_80144230
void __ARChecksize(void);
void __ARClearInterrupt(void);
void __ARHandler(__OSInterrupt exception, OSContext* context);
void __ARReadDMA(u32 mmem_addr, u32 aram_addr, u32 length);
void __ARWaitForDMA(void);
void __ARWriteDMA(u32 mmem_addr, u32 aram_addr, u32 length);
extern const char* __ARVersion;
extern BOOL __AR_init_flag;
extern void (*__AR_Callback)();
extern u32 __AR_StackPointer;
extern u32 __AR_FreeBlocks;
extern u32*  __AR_BlockLength;
#include <dolphin.h>
#include <dolphin/ar.h>
#include "fake_tgmath.h"
#include "__ar.h"

u32 ARInit(u32* stack_index_addr, u32 num_entries) {
    BOOL old;
    u16 refresh;

    if (__AR_init_flag == TRUE) {
        return 0x4000;
    }

    OSRegisterVersion(__ARVersion);

    old = OSDisableInterrupts();
    __AR_Callback = NULL;
    __OSSetInterruptHandler(6, __ARHandler);
    __OSUnmaskInterrupts(0x02000000);
    __AR_StackPointer = 0x4000;
    __AR_FreeBlocks = num_entries;
    __AR_BlockLength = stack_index_addr;
    refresh = __DSPRegs[13] & 0xFF;

    ASSERTMSGLINE(590, (refresh <= 196.0f), "ARInit(): ILLEGAL SDRAM REFRESH VALUE\n");
    __DSPRegs[13] = (u16)((__DSPRegs[13] & ~0xFF) | (refresh & 0xFF));

    __ARChecksize();
    __AR_init_flag = TRUE;
    OSRestoreInterrupts(old);
    return __AR_StackPointer;
}
