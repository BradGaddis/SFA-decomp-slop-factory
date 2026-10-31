#include "types.h"

typedef struct {
    s32 field_0;
    s32 field_4;
} Obj;

extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);

s32 __CARDPutControlBlock(Obj *arg0, s32 arg1) {
    s32 level;

    level = OSDisableInterrupts();
    if (arg0->field_0 != 0) {
        arg0->field_4 = arg1;
    } else if (arg0->field_4 == -1) {
        arg0->field_4 = arg1;
    }
    OSRestoreInterrupts(level);
    return arg1;
}
