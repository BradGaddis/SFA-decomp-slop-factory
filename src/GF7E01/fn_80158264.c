#include <dolphin.h>
#include "__gx.h"

extern void (*lbl_803868DC)(void);
extern u8 lbl_803868E0;
extern OSThreadQueue lbl_803868E4;
extern void fn_80136D30(OSThreadQueue *);

#define DrawDoneCB lbl_803868DC
#define DrawDone lbl_803868E0
#define FinishQueue lbl_803868E4
#define OSWakeupThread fn_80136D30

void fn_80158264(__OSInterrupt interrupt, OSContext *context) {
    OSContext exceptionContext;
    u32 reg;

    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(0, reg, 1, 3, 1);
    GX_SET_PE_REG(5, reg);
    DrawDone = 1;
    if (DrawDoneCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        DrawDoneCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    OSWakeupThread(&FinishQueue);
}
