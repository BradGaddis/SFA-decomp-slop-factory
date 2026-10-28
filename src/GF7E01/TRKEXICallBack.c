#include "types.h"

extern void OSEnableScheduler(void);
extern void TRKLoadContext(void *context, u32 flags);

void TRKEXICallBack(u32 arg0, void *arg1) {
    OSEnableScheduler();
    TRKLoadContext(arg1, 0x500);
}
