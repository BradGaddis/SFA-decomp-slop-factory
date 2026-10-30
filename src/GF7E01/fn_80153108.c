#include "types.h"

typedef struct {
    s32 field_0;
    u32 field_4;
    u8 pad8[0x1C];
    u32 field_24;
    u8 pad28[0xB8];
    u8 field_E0[0x20];
} Entry;

extern u8 lbl_802F9820[];
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void fn_80137BD0(s32, s32);
extern void fn_80138000(s32);
extern void fn_8012E338(void *);

void fn_80153108(s32 arg0, u32 arg1) {
    Entry *p;
    s32 level;

    p = (Entry *) (lbl_802F9820 + arg0 * 0x110);
    level = OSDisableInterrupts();
    if (p->field_0 != 0) {
        fn_80137BD0(arg0, 0);
        fn_80138000(arg0);
        fn_8012E338(p->field_E0);
        p->field_0 = 0;
        p->field_4 = arg1;
        p->field_24 = 0;
    }
    OSRestoreInterrupts(level);
}
