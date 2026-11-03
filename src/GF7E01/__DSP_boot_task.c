#include "types.h"

/* __DSP_boot_task(DSPTaskInfo* task) -- Dolphin SDK src/dsp/dsp_task.c.
 *
 * 0x8014E51C..0x8014E6A8. dsp.c/dsp_task.c were one translation unit in the
 * shipped SDK, so its format strings share one pool; the six strings this
 * function prints start at lbl_80269C70 (0x20 apart) and the strings for
 * __DSP_add_task follow at +0x110. The retail split object therefore refers to
 * the pool symbol and carries no data of its own, which is why the format
 * strings are kept as literals here and the pooled label is redirected to
 * lbl_80269C70 after compiling (tools/strpool_extern.py).
 *
 * The mail helpers are their own split units; they are called under their
 * retail symbol names. Both assertions in the shipped source are compiled out
 * of this release build, but the `volatile u32 mail` store survives.
 */

typedef struct DSPTaskInfo DSPTaskInfo;

struct DSPTaskInfo {
    /* 0x00 */ volatile u32 state;
    /* 0x04 */ volatile u32 priority;
    /* 0x08 */ volatile u32 flags;
    /* 0x0C */ u16* iram_mmem_addr;
    /* 0x10 */ u32 iram_length;
    /* 0x14 */ u32 iram_addr;
    /* 0x18 */ u16* dram_mmem_addr;
    /* 0x1C */ u32 dram_length;
    /* 0x20 */ u32 dram_addr;
    /* 0x24 */ u16 dsp_init_vector;
    /* 0x26 */ u16 dsp_resume_vector;
};

extern u32 fn_8014DCB8(void);       /* DSPCheckMailToDSP */
extern u32 fn_8014DCC8(void);       /* DSPCheckMailFromDSP */
extern u32 DSPReadMailFromDSP(void);       /* DSPReadMailFromDSP */
extern void DSPSendMailToDSP(u32 mail);  /* DSPSendMailToDSP */
extern void fn_8014DF08(const char* fmt, ...); /* __DSP_debug_printf */

void __DSP_boot_task(DSPTaskInfo* task) {
    volatile u32 mail;

    /* ASSERTMSGLINE(634, task != NULL, ...) */
    while (fn_8014DCC8() == 0)
        ;

    mail = DSPReadMailFromDSP();
    /* ASSERTMSGLINEV(640, mail == 0x8071FEED, ...) */

    DSPSendMailToDSP(0x80F3A001);
    while (fn_8014DCB8() != 0)
        ;

    DSPSendMailToDSP((u32)task->iram_mmem_addr);
    while (fn_8014DCB8() != 0)
        ;

    DSPSendMailToDSP(0x80F3C002);
    while (fn_8014DCB8() != 0)
        ;

    DSPSendMailToDSP(task->iram_addr & 0xFFFF);
    while (fn_8014DCB8() != 0)
        ;

    DSPSendMailToDSP(0x80F3A002);
    while (fn_8014DCB8() != 0)
        ;

    DSPSendMailToDSP(task->iram_length);
    while (fn_8014DCB8() != 0)
        ;

    DSPSendMailToDSP(0x80F3B002);
    while (fn_8014DCB8() != 0)
        ;

    DSPSendMailToDSP(0);
    while (fn_8014DCB8() != 0)
        ;

    DSPSendMailToDSP(0x80F3D001);
    while (fn_8014DCB8() != 0)
        ;

    DSPSendMailToDSP(task->dsp_init_vector);
    while (fn_8014DCB8() != 0)
        ;

    fn_8014DF08("DSP is booting task: 0x%08X\n", (u32)task);
    fn_8014DF08("__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n", (u32)task->iram_mmem_addr);
    fn_8014DF08("__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n", task->iram_addr);
    fn_8014DF08("__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n", task->iram_length);
    fn_8014DF08("__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n", task->dram_length);
    fn_8014DF08("__DSP_boot_task()  : Start Vector  : 0x%08X\n", task->dsp_init_vector);
}
