#include "types.h"

typedef struct {
    u32 field_0;
    u8 pad4[4];
    u32 field_8;
} Obj;

extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void __DSP_insert_task(Obj *);
extern void __DSP_boot_task(Obj *);
extern Obj *lbl_80386880;

Obj *DSPAddTask(Obj *arg0) {
    s32 level;

    level = OSDisableInterrupts();
    __DSP_insert_task(arg0);
    arg0->field_0 = 0;
    arg0->field_8 = 1;
    OSRestoreInterrupts(level);
    if (arg0 == lbl_80386880) {
        __DSP_boot_task(arg0);
    }
    return arg0;
}
