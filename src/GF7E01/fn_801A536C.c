#include "types.h"

typedef struct {
    u8 pad00[8];
    s32 field_8;
    u8 pad0C[0x964];
    u8 field_970[0x20];
    u8 pad990[0x2F8];
    u32 field_C88;
    u32 field_C8C;
} Obj;

__declspec(section ".data") extern u32 lbl_802971C0;
extern Obj lbl_80350F48;

extern s32 OSDisableInterrupts(void);
extern void OSDisableScheduler(void);
extern void *fn_80135E0C(void);
extern u32 fn_80136EF4(void);
extern void fn_80136E34(void *, u32);
extern void OSEnableScheduler(void);
extern void OSRestoreInterrupts(s32);
extern void fn_8013684C(void *);

void fn_801A536C(void) {
    Obj *p = &lbl_80350F48;
    s32 irq;
    void *a;
    u32 b;

    if (p->field_8 == 0) {
        irq = OSDisableInterrupts();
        OSDisableScheduler();
        p->field_C8C = 1;
        a = fn_80135E0C();
        b = fn_80136EF4();
        fn_80136E34(a, lbl_802971C0);
        p->field_C88 = b;
        p->field_C8C = 0;
        OSEnableScheduler();
        OSRestoreInterrupts(irq);
        fn_8013684C(p->field_970);
    }
    p->field_8++;
}
