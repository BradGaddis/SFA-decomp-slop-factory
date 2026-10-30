#include "types.h"

typedef struct {
    u32 field_0;
    u8 pad4[4];
    u32 field_8;
} Obj;

extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void fn_8014E6A8(Obj *);
extern void fn_8014E51C(Obj *);
extern Obj *lbl_80386880;

Obj *fn_8014DDD0(Obj *arg0) {
    s32 level;

    level = OSDisableInterrupts();
    fn_8014E6A8(arg0);
    arg0->field_0 = 0;
    arg0->field_8 = 1;
    OSRestoreInterrupts(level);
    if (arg0 == lbl_80386880) {
        fn_8014E51C(arg0);
    }
    return arg0;
}
