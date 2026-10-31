#include "types.h"

extern BOOL OSDisableInterrupts(void);

void MWEnterCriticalSection(BOOL* p) {
    *p = OSDisableInterrupts();
}
