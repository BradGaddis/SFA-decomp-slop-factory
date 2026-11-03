#include <dolphin.h>

extern DVDLowCallback Callback_80386598;

void AlarmHandlerForTimeout_8013B804(OSAlarm* alarm, OSContext* context) {
    DVDLowCallback cb;
    OSContext exceptionContext;

    __OSMaskInterrupts(0x400);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    cb = Callback_80386598;
    Callback_80386598 = NULL;
    if (cb) {
        cb(0x10);
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
