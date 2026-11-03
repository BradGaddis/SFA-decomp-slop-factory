#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"

void AlarmHandlerForTimeout(OSAlarm* alarm, OSContext* context);
extern DVDLowCallback Callback_80386598;

static void AlarmHandlerForTimeout(OSAlarm* alarm, OSContext* context) {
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
