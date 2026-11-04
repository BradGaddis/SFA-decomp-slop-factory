#include "types.h"

typedef void (*CbFn)(s32);

typedef struct {
    u8 pad00[0xC];
    s32 field_C;
    u8 pad10[0x18];
    CbFn field_28;
} Cmd;

extern void stateTimeout(void);
extern void fn_8013CDA0(void);
extern void stateReady_8013DA90(void);
extern void __DVDFSInit(void);
extern u8 DummyCommandBlock_802DE6C0[];
extern Cmd *executing_803865F8;
extern s32 lbl_8038662C;

void fn_8013CC40(u32 arg0) {
    Cmd *cb;

    if (arg0 == 0x10) {
        stateTimeout();
    } else if (arg0 & 1) {
        lbl_8038662C = 0;
        __DVDFSInit();
        cb = executing_803865F8;
        executing_803865F8 = (Cmd *) DummyCommandBlock_802DE6C0;
        cb->field_C = 0;
        if (cb->field_28 != 0) {
            cb->field_28(0);
        }
        stateReady_8013DA90();
    } else {
        fn_8013CDA0();
    }
}
