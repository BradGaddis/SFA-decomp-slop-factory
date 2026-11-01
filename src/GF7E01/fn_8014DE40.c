/* dsp.c: shipped SDK source, reproduced as the retail object fn_8014DE40.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define __DSP_curr_task lbl_80386884
#define __DSP_rude_task lbl_80386874
#define __DSP_rude_task_pending lbl_80386870
#include <dolphin/dsp.h>
#include <dolphin/os.h>

#define DSPAssertTask fn_8014DE40
static void DSPAssertInt(void);
extern DSPTaskInfo* __DSP_rude_task;
extern int __DSP_rude_task_pending;
#include <stddef.h>
#include <dolphin.h>
#include <dolphin/hw_regs.h>
#include "__dsp.h"
static inline void DSPAssertInt(void) {
    BOOL old;
    u16 tmp;

    old = OSDisableInterrupts();
    tmp = __DSPRegs[5];
    tmp = (tmp & ~0xA8) | 2;
    __DSPRegs[5] = tmp;
    OSRestoreInterrupts(old);
}

DSPTaskInfo* DSPAssertTask(DSPTaskInfo* task) {
    s32 old;

    ASSERTMSGLINE(623, __DSP_init_flag == 1, "DSPAssertTask(): DSP driver not initialized!\n");
    ASSERTMSGLINE(624, task->flags & 1, "DSPAssertTask(): Specified task not in active task list!\n");

    old = OSDisableInterrupts();

    if (__DSP_curr_task == task) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = 1;
        OSRestoreInterrupts(old);
        return task;
    }

    if (task->priority < __DSP_curr_task->priority) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = 1;
        if (__DSP_curr_task->state == 1) {
            DSPAssertInt();
        }
        OSRestoreInterrupts(old);
        return task;
    }

    OSRestoreInterrupts(old);
    return NULL;
}
