#include "types.h"

typedef struct {
    u8 pad00[0x30];
    void *field_30;
    void *field_34;
    void *field_38;
} Obj;

typedef void (*FreeFn)(void *);

extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern FreeFn lbl_8038587C;

s32 fn_8014BA98(Obj *arg0) {
    s32 level;

    level = OSDisableInterrupts();
    if (arg0->field_30 != 0) {
        lbl_8038587C(arg0->field_30);
    }
    if (arg0->field_34 != 0) {
        lbl_8038587C(arg0->field_34);
    }
    if (arg0->field_38 != 0) {
        lbl_8038587C(arg0->field_38);
    }
    arg0->field_30 = 0;
    arg0->field_34 = 0;
    arg0->field_38 = 0;
    OSRestoreInterrupts(level);
    return 1;
}
