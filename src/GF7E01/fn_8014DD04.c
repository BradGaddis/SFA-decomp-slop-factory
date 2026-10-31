#include "types.h"

/* DSPInit() -- Dolphin SDK src/dsp/dsp.c.
 *
 * 0x8014DD04..0x8014DDC8. The SDK globals this unit touches are split into
 * their own data units, and the format strings mwcc pooled for dsp.c live in
 * lbl_80269BF0:
 *
 *   +0x00  "<< Dolphin SDK - DSP\trelease build: Apr  5 2004 04:15:32 (0x2301) >>"
 *   +0x48  "DSPInit(): Build Date: %s %s\n"
 *   +0x68  "Apr  5 2004"
 *   +0x74  "04:15:32"
 *
 * The __DSP_debug_printf / __OSSetInterruptHandler / fn_8014DF58 references are
 * the retail split symbols of __DSP_debug_printf, __OSSetInterruptHandler and
 * __DSPHandler, exactly as the retail object relocates them.
 */

volatile u16 __DSPRegs[] : 0xCC005000;

extern char lbl_80269BF0[];
extern const char* lbl_80385880; /* __DSPVersion */
extern s32 lbl_80386868;         /* __DSP_init_flag */
extern void* lbl_80386878;       /* __DSP_tmp_task */
extern void* lbl_8038687C;       /* __DSP_last_task */
extern void* lbl_80386880;       /* __DSP_first_task */
extern void* lbl_80386884;       /* __DSP_curr_task */

extern void fn_8014DF08(const char* fmt, ...); /* __DSP_debug_printf */
extern void fn_8014DF58(s32 intr, void* context); /* __DSPHandler */
extern void OSRegisterVersion(const char* version);
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL level);
extern void __OSSetInterruptHandler(s32 interrupt, void (*handler)(s32, void*));
extern void __OSUnmaskInterrupts(u32 mask);

void fn_8014DD04(void) {
    BOOL old;
    u16 tmp;

    fn_8014DF08(lbl_80269BF0 + 0x48, lbl_80269BF0 + 0x68, lbl_80269BF0 + 0x74);

    if (lbl_80386868 == 1)
        return;

    OSRegisterVersion(lbl_80385880);

    old = OSDisableInterrupts();
    __OSSetInterruptHandler(7, fn_8014DF58); /* __OS_INTERRUPT_DSP_DSP */
    __OSUnmaskInterrupts(0x01000000);        /* OS_INTERRUPTMASK_DSP_DSP */

    tmp = __DSPRegs[5];
    tmp = (tmp & ~0xA8) | 0x800;
    __DSPRegs[5] = tmp;

    tmp = __DSPRegs[5];
    __DSPRegs[5] = tmp & ~0xAC;

    lbl_80386880 = lbl_8038687C = lbl_80386884 = lbl_80386878 = NULL;
    lbl_80386868 = 1;

    OSRestoreInterrupts(old);
}
